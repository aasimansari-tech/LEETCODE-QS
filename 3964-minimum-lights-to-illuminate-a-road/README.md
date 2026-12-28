<h2><a href="https://leetcode.com/problems/minimum-lights-to-illuminate-a-road">3964. Minimum Lights to Illuminate a Road</a></h2><h3>Medium</h3><hr><p>Given an integer array <code>lights</code> of length <code>n</code> where a bulb at position <code>i</code> with value <code>v &gt; 0</code> illuminates <code>[max(0, i - v), min(n - 1, i + v)]</code>, return the minimum number of additional bulbs (each illuminating <code>[max(0, j - 1), min(n - 1, j + 1)]</code>) needed to make every position visible.</p>
<p><strong>Constraints:</strong></p>
<ul>
	<li><code>1 &lt;= n == lights.length &lt;= 10<sup>5</sup></code></li>
	<li><code>0 &lt;= lights[i] &lt;= n</code></li>
</ul>
