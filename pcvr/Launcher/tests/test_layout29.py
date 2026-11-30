import unittest
from pcvr_layout29 import position
class LayoutTests(unittest.TestCase):
 def test_access_controls_and_console_fit(self):
  for h in [360,400,480,550,700,900,1200]:
   for ratio in [.45,.68,.78,.82,1,float('nan')]:
    for bottom in [200,260,300]:
     at=position(h,ratio,bottom)
     self.assertGreaterEqual(at,min(bottom+12,h-min(130,max(60,int(h*.22)))))
     self.assertGreaterEqual(h-at,min(130,max(60,int(h*.22))))
 def test_default_starts_below_old_split(self):
  self.assertGreater(position(550,.78),int(550*.68))
 def test_small_windows_remain_bounded(self):
  for h in range(1,160):self.assertTrue(0<=position(h,.78,300)<=h)
if __name__=='__main__':unittest.main()
