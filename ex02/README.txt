Basic implementation of the Ford-Johnson Algorithm with deque(sic!) or vector containers.
The sorting happens in place - only swaping (pairing phase) and rotating (insertion phase) 
within the array.
That theoretically runs on n2log(n)...

A more advance version use both a vector and Red-Black OSTs :
The Vector serves as start and finish points and for the swaping (aka pairing) phase.
The Red-Black OSTs are generated on the fly when the recursion rolls back.
They serve the insertion phase. 
Thus the insertions run in a more adequate O(log(n)), 
giving the whole algorythm a nlog(n)^2 time complexity.

The Vector + RB-OST implementation has more overhead than the pure vector one,
the break-even point being between N = 10^4 and N = 10^5.
(At N = 10^6, the advantage of Vector + RB-OST is already at a factor >10, 
compared to the pure vector implementation.)

Sources : 
* Art Of Computer Programming, Vol.3. Merge Insertion, Page 184;
* Introduction to Algorithms, Fourth edition (CLRS).