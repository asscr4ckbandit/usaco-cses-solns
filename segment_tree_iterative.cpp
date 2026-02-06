class ST{
public:
	void build(){
		// do this rest while taking inputs lol
		for(int i=N1-1; i>0; i--){
			seg[i] = seg[2*i] + seg[2*i+1];
		}
	}

	void update(int ind, ll val){
		ll seg_ind = ind + N1;
		seg[seg_ind] += val;
		while(seg_ind>1){
			seg_ind /= 2;
			seg[seg_ind] = seg[2*seg_ind] + seg[2*seg_ind + 1];
		}
	}

	ll query(int low, int high){
		low += N1;
		high += N1;
		ll sum =0;
		while(low <= high){
			if(low%2){
				sum += seg[low];
				low++;
			}
			if((high%2)==0){
				sum += seg[high];
				high--;
			}
			low /= 2;
			high /= 2;
		}
		return sum;
	}

	int calc(int lo, int hi)
	{
		int res = 0;
		auto it = freq2.lower_bound(lo);
		while(it != freq2.end() && it->first <= hi){
			res += it->second;
			it++;
		}
		return res;
	}
};