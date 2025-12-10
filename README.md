<html lang="en">
<head>
<meta charset="UTF-8">

</head>

<body style="font-family: Arial, sans-serif; line-height: 1.6; max-width: 900px; margin:auto;">

<h1>📘 SocialNet Simulator</h1>

<p>
A fully in-memory <strong>C++ social network backend simulator</strong> implementing users, friendships, posts, friend recommendations, 
and degrees of separation. Uses <strong>manual data structures</strong> such as AVL Trees, Merge Sort, and BFS traversal — without relying 
on STL for advanced structures.  
</p>

<hr>

<h2>🧭 Overview</h2>
<p>
This project models core backend features of a social network:
</p>
<ul>
  <li>User creation</li>
  <li>Post management (AVL Trees)</li>
  <li>Friendships</li>
  <li>Friend recommendations</li>
  <li>Shortest path between users (Degrees of Separation)</li>
  <li>Sorted friend lists</li>
</ul>

<p>All operations are safe, error-handled, and run completely in memory.</p>

<hr>

<h2>🧱 Data Structures Implemented Manually</h2>

<h3>👤 User</h3>
<ul>
  <li><strong>username</strong></li>
  <li><strong>friends</strong> – vector of usernames</li>
  <li><strong>posts</strong> – AVL tree storing posts chronologically</li>
</ul>

<h3>📝 PostNode (AVL Tree Node)</h3>
<ul>
  <li><strong>timestamp</strong> – strictly increasing ID</li>
  <li><strong>original_content</strong></li>
  <li><strong>lowercase_content</strong> – for case-insensitive comparisons</li>
  <li><strong>left / right</strong> pointers</li>
  <li><strong>height</strong> for balancing</li>
</ul>

<h3>🌳 AVLTree</h3>
<p>Self-balancing binary search tree for fast post storage & retrieval.</p>
<ul>
  <li><strong>root</strong></li>
  <li><strong>timestampCounter</strong></li>
</ul>

<h3>🌐 Graph</h3>
<ul>
  <li><code>map&lt;string, User&gt; users</code> – mapping lowercase username → User</li>
</ul>

<h3>🛠 Helper Functions</h3>
<ul>
  <li><strong>toLowerCase()</strong> – uniform username handling</li>
  <li><strong>contains()</strong> – friend existence check</li>
  <li><strong>mergeSort()</strong> – alphabetical sorting</li>
  <li><strong>mergeSortRec()</strong> – sorting recommendations by mutual count</li>
</ul>

<hr>

<h2>⚙️ Features & Commands</h2>

<h3>1. ADD_USER / CREATE &lt;username&gt;</h3>
<p>Create a new user. Handles duplicate usernames.</p>

<h3>2. ADD_FRIEND &lt;user1&gt; &lt;user2&gt;</h3>
<ul>
  <li>Bidirectional friendship</li>
  <li>Error handling for invalid or duplicate friendships</li>
</ul>

<h3>3. ADD_POST &lt;username&gt; "content"</h3>
<ul>
  <li>Add new post stored in AVL tree</li>
  <li>Error if user missing or content empty</li>
</ul>

<h3>4. OUTPUT_POSTS &lt;username&gt;</h3>
<p>Reverse inorder traversal → newest posts first.</p>

<h3>5. LIST_FRIENDS &lt;username&gt;</h3>
<p>Sorted alphabetically using custom merge sort.</p>

<h3>6. SUGGEST_FRIENDS &lt;username&gt; &lt;N&gt;</h3>
<ul>
  <li>Based on mutual friend count (desc)</li>
  <li>Alphabetical tiebreaker</li>
</ul>

<h3>7. DEGREES_OF_SEPARATION &lt;user1&gt; &lt;user2&gt;</h3>
<ul>
  <li>Shortest connection path using BFS</li>
  <li>Returns 0 if same user</li>
  <li>Prints clean message if no path exists</li>
</ul>

<h3>8. EXIT</h3>
<p>Gracefully stops program with <strong>EXIT DONE</strong>.</p>

<hr>

<h2>🔧 Compilation</h2>

<pre><code>g++ long_assignment2.cpp -o long_assignment2</code></pre>

<h2>▶️ Running</h2>
<pre><code>./long_assignment2</code></pre>

<hr>

<h2>⚠️ Error Handling</h2>
<ul>
  <li>User existence checked before all operations</li>
  <li>Prevents self-friendship & duplicate friendships</li>
  <li>Empty posts handled gracefully</li>
  <li>BFS & recommendations report missing connections clearly</li>
  <li>No crashes — safe messages for all invalid inputs</li>
</ul>

<hr>

<h2>⌨️ Input Format</h2>
<p>Commands are typed line-by-line. The parser extracts the command and arguments automatically.</p>

<h3>Example Input:</h3>

<pre><code>
ADD_USER Ram
ADD_USER Ravi
ADD_USER Ronit
ADD_USER Rani
ADD_USER Rupal

ADD_FRIEND Ram Ravi
ADD_FRIEND Ravi Ronit
ADD_FRIEND Ronit Rani

DEGREES_OF_SEPARATION Ram Rani
DEGREES_OF_SEPARATION Ram Rupal

SUGGEST_FRIENDS Ram 3
SUGGEST_FRIENDS Rupal 3
</code></pre>

<hr>

<h2>📄 Repository Description (Use on GitHub)</h2>

<p><strong>Short Description:</strong></p>
<p>
An in-memory C++ social network simulator using custom AVL trees, merge sort, graph BFS, and manual data structures for posts, friendships, and recommendations.
</p>

<p><strong>Technical Variant:</strong></p>
<p>
C++ social network backend model with AVL-based posts, BFS-based degrees of separation, and custom friend recommendation algorithms.
</p>

<hr>

</body>
</html>
