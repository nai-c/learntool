# leetcode 打卡 day8

1、左子树所有节点的值都小于等于根节点的值
2、右子树所有节点的值都大于等于根节点的值
3、左右子树都是BST

## [98. 验证二叉搜索树](https://leetcode.cn/problems/validate-binary-search-tree/)

```cpp
class Solution {
public:
    bool isValidBST(TreeNode* root) {
        return isValidBST(root,nullptr,nullptr);
    }
    bool isValidBST(TreeNode* root,TreeNode* min,TreeNode* max)
    {
        if(root ==nullptr)return true;
        if(min !=nullptr&&min->val>=root->val)
            return false;
        if(max!=nullptr&&max->val<=root->val)
            return false;
        return isValidBST(root->left,min,root)&&isValidBST(root->right,root,max);
    }
};
```

## [700. 二叉搜索树中的搜索](https://leetcode.cn/problems/search-in-a-binary-search-tree/)
```cpp
class Solution
{
public:
    TreeNode *searchBST(TreeNode *root, int val)
    {
        if (root == nullptr)
            return nullptr;
        if (root->val > val)
            return searchBST(root->left, val);
        if (root->val < val)
            return searchBST(root->right, val);
        return root;
    }
    //  TreeNode* searchBST(TreeNode* root, int val) {
    //     if(root == nullptr) return nullptr;
    //     if(root->val == val) return root;
    //     TreeNode* left =searchBST(root->left,val);
    //     TreeNode* right =searchBST(root->right,val);
    //     return left != nullptr?left:right;
    // }
};
```

## [701. 二叉搜索树中的插入操作](https://leetcode.cn/problems/insert-into-a-binary-search-tree/)

```cpp
class Solution
{
public:
    TreeNode *insertIntoBST(TreeNode *root, int val)
    {
        if (root == nullptr)
           return new TreeNode(val);
        if (root->val > val)
            root->left = insertIntoBST(root->left, val);
        if (root->val < val)
            root->right = insertIntoBST(root->right, val);
        return root;
    }
};
```

## [450. 删除二叉搜索树中的节点](https://leetcode.cn/problems/delete-node-in-a-bst/)

```cpp
class Solution {
public:
    TreeNode* deleteNode(TreeNode* root, int key) {
        if(root == nullptr)return nullptr;
        if(root->val == key)
        {
            if(root->left == nullptr)return root->right;
            if(root->right == nullptr) return root->left;
            TreeNode* minNode = getMin(root->right);
            root->right = deleteNode(root->right,minNode->val);
            minNode->left = root->left;
            minNode->right = root->right;
            root = minNode;
        }
        else if(root->val > key)
            root->left = deleteNode(root->left,key);
        else if(root->val <key)
            root->right = deleteNode(root->right,key);
        return root;
    }
    TreeNode* getMin(TreeNode* node)
    {
        while (node->left != nullptr)
        {
            node=node->left;
        }
        return node;
        
    }
};
```