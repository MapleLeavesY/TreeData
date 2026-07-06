#pragma once
#include <algorithm>
#include <queue>
#include <stack>
#include <utility>
#include <vector>
struct TreeNode
{
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int val) : val(val), left(nullptr), right(nullptr) {}
    TreeNode(int val, TreeNode* left) : val(val), left(left), right(nullptr) {}
    TreeNode(int val, TreeNode* left, TreeNode* right) : val(val), left(left), right(right) {} 
};


bool Insert(TreeNode*& treeNode, int target)
{
    if(treeNode == nullptr)
    {
        treeNode = new TreeNode(target);
        return true;
    }
    
    if(treeNode->val > target) { return Insert(treeNode->left, target); }
    if(treeNode->val < target) { return Insert(treeNode->right, target); }

    return false;
}

bool Search(TreeNode*& treeNode, int val)
{
    if (treeNode == nullptr) return false;

    if(treeNode->val == val) return true;
    
    if(treeNode->val > val) { return Search(treeNode->left, val); }
    if(treeNode->val < val) { return Search(treeNode->right, val); }

    return false;
}

int FindMin(TreeNode*& treeNode)
{
    if(treeNode == nullptr) return -1;
    TreeNode* temp = treeNode;
    while(temp->left != nullptr)
    {
        temp = temp->left;
    }
    return temp->val;
}
int FindMax(TreeNode*& treeNode)
{
    if(treeNode == nullptr) return -1;
    TreeNode* temp = treeNode;
    while(temp->right != nullptr)
    {
        temp = temp->right;
    }
    return temp->val;
}   

int FindDepth(TreeNode* root)
{//广度优先算法BFS--层序遍历
    if(root == nullptr) return -1;

    std::queue<TreeNode*> que;
    que.push(root);
    int result = -1;

    while(!que.empty())
    {
        int level = static_cast<int>(que.size());

        result++;
        while(level--)
        {
            TreeNode* temp = que.front();
            que.pop();

            if(temp->left != nullptr) que.push(temp->left);
            if(temp->right != nullptr) que.push(temp->right);
        }
    }
    return result;
}
int FindHeight_01(TreeNode* root)
{//深度优先算法DFS--查深度
    if(root == nullptr) return -1;
    int result = 0;
    std::stack<std::pair<TreeNode*, int>> stack;

    stack.push({ root, 0 });
    while(stack.empty())
    {
        TreeNode* temp = stack.top().first;
        int number = std::max(result, stack.top().second);
        stack.pop();

        result = std::max(result, number);

        if(temp->right != nullptr) stack.push({ temp->right, number + 1 });
        if(temp->left != nullptr) stack.push({ temp->left, number + 1 });
    }
    return result;
}

int FindDepthMax(TreeNode* root)
{
    if(root == nullptr) return -1;
    int result = 0;
    std::stack<std::pair<TreeNode*, int>> stack;
    stack.push({ root, 0 });
    while(!stack.empty())
    {
        TreeNode* temp = stack.top().first;
        int levelLayer = stack.top().second;
        stack.pop();

        result = std::max(result, levelLayer);

        if(temp->right != nullptr) { stack.push({ temp->right, levelLayer + 1 }); }
        if(temp->left != nullptr) { stack.push({ temp->left, levelLayer + 1 }); }
    }
    return result;
}
