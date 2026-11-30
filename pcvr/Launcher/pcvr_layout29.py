"""Keep the telemetry divider below the access controls after real geometry settles."""
import math

def position(height,ratio,button_bottom=0):
    height=max(1,int(height))
    if not isinstance(ratio,(int,float)) or not math.isfinite(ratio):ratio=.78
    # Preserve room for the notebook controls and a compact usable console.
    console_min=min(130,max(60,int(height*.22)))
    upper=max(0,height-console_min)
    return min(upper,max(int(height*max(.60,min(.86,ratio))),int(button_bottom)+12))

class TelemetryLayout:
    def __init__(self,panes,notebook,actions,appearance):
        self.panes=panes;self.notebook=notebook;self.actions=actions;self.appearance=appearance
        self.ratio=max(.78,appearance.pane_ratio);self.pending=None;self.height=0
        panes.bind('<Map>',self.schedule,add='+')
        panes.bind('<Configure>',self.configured,add='+')
        panes.bind('<ButtonRelease-1>',self.remember,add='+')
        panes.bind('<Destroy>',self.destroyed,add='+')
        self.schedule()
    def configured(self,event):
        if event.widget==self.panes and self.panes.winfo_height()!=self.height:self.schedule()
    def schedule(self,event=None):
        if self.pending is None:self.pending=self.panes.after_idle(self.restore)
    def restore(self):
        self.pending=None
        if not self.panes.winfo_exists() or not self.panes.winfo_ismapped():return
        height=self.panes.winfo_height()
        if height<2:return
        self.height=height
        bottom=self.actions.winfo_rooty()+self.actions.winfo_height()-self.panes.winfo_rooty()
        self.panes.sashpos(0,position(height,self.ratio,bottom))
    def remember(self,event):
        if event.widget!=self.panes or self.panes.winfo_height()<2:return
        self.ratio=self.panes.sashpos(0)/self.panes.winfo_height()
        self.appearance.set_pane(self.ratio)
    def destroyed(self,event):
        if event.widget==self.panes and self.pending is not None:
            self.panes.after_cancel(self.pending);self.pending=None
