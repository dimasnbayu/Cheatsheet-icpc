int lengthOfLIS(vector<int>& nums) {
  vector<int> towers;  // stores topmost block of each tower
  for(int block : nums) {
    // Find leftmost tower where block can fit
    auto pos = lower_bound(towers.begin(), towers.end(), block);
    if(pos == towers.end()) {
      towers.push_back(block);  // Need new tower
    } else {
      *pos = block;  // Replace topmost block
    }
  }
  return towers.size();  // Number of towers = LIS length
}