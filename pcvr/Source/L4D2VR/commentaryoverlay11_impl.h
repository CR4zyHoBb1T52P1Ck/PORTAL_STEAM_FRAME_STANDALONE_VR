#pragma once
#include "commentary11.h"
#include "commentaryraster11.h"
void VR::UpdateCommentaryOverlay() {
 if(!m_Overlay)return;
 const bool inGame=m_Game&&m_Game->IsInGame();
 const bool visible=m_Graphics.commentaryHud&&inGame&&m_SystemFocus.focused
  &&!m_Game->IsCursorVisible()&&!m_GraphicsOpen;
 auto hide=[&](){if(m_CommentaryHandle)m_Overlay->HideOverlay(m_CommentaryHandle);};
 if(!inGame||!m_IsVREnabled){hide();m_CommentaryLifecycle.Reset();return;}
 if(!m_SystemFocus.focused){hide();return;}
 const auto now=GetTickCount64();if(!m_CommentaryLifecycle.Poll(now))return;
 const auto readable=[](uintptr_t p,size_t n){return SigScanner::IsReadable(p,n);};
 // The retail profile is immutable for this process; all dynamic pointers and
 // fields are checked again per sample. No scan, VGUI draw, or native call.
 static const auto binding=Commentary11::Binding::Resolve(reinterpret_cast<uintptr_t>(GetModuleHandleA("client.dll")),readable);
 static bool logged=false;if(!logged){logged=true;PortalVrLog("Commentary lightweight profile qualified=%d nativeHUD=disabled pollingHz=10 raster=512x112",bool(binding));}
 const auto sample=binding.Read(readable);
 if(m_CommentaryLifecycle.Complete(sample)) {
  // CHudCommentary::Paint normally does this at its exact native end time.
  // Native HUD drawing remains disabled. Keep this semantic side effect once
  // per real node/start, without a wall-clock timeout or audio estimate.
  m_Game->ClientCmd_Unrestricted("commentary_finishnode\n");
  PortalVrLog("Commentary native completion handle=%x start=%f end=%f now=%f",sample.handle,sample.start,sample.end,sample.now);
 }
 if(!visible||!sample.known||!sample.active||sample.finished){hide();return;}
 if(!m_CommentaryHandle) {
  m_Overlay->CreateOverlay("portal.pcvr.commentary.progress","Portal commentary playback",&m_CommentaryHandle);if(!m_CommentaryHandle)return;
  m_Overlay->SetOverlayInputMethod(m_CommentaryHandle,vr::VROverlayInputMethod_None);
  m_Overlay->SetOverlayFlag(m_CommentaryHandle,vr::VROverlayFlags_VisibleInDashboard,false);
  m_Overlay->SetOverlayFlag(m_CommentaryHandle,vr::VROverlayFlags_SortWithNonSceneOverlays,false);
  m_Overlay->SetOverlaySortOrder(m_CommentaryHandle,100);
  m_Overlay->SetOverlayWidthInMeters(m_CommentaryHandle,.65f);
  const vr::HmdMatrix34_t pose={1,0,0,0,0,1,0,-.27f,0,0,1,-1.1f};
  m_Overlay->SetOverlayTransformTrackedDeviceRelative(m_CommentaryHandle,vr::k_unTrackedDeviceIndex_Hmd,&pose);
 }
 if(!m_CommentaryPending) {
  const auto pixels=Commentary11::Pixels(sample);
  const auto result=UploadOverlayFile(m_CommentaryHandle,pixels,Commentary11::Width,Commentary11::Height,"commentary-progress");
  m_CommentaryPending=result==vr::VROverlayError_None;
  if(!m_CommentaryPending)m_CommentaryReady=false;
 }
 if(m_CommentaryReady)m_Overlay->ShowOverlay(m_CommentaryHandle);else hide();
 static uint32_t lastHandle=0xffffffff;static float lastStart=-1;
 if(lastHandle!=sample.handle||lastStart!=sample.start){lastHandle=sample.handle;lastStart=sample.start;
  PortalVrLog("Commentary native playback handle=%x start=%f end=%f duration=%f",sample.handle,sample.start,sample.end,sample.end-sample.start);}
}
