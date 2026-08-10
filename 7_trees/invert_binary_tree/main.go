package invertbinarytree

type TreeNode struct {
	Val   int
	Left  *TreeNode
	Right *TreeNode
}

func invertTree(root *TreeNode) *TreeNode {
	if root != nil {
		root.Left, root.Right = root.Right, root.Left
		invertTree(root.Left)
		invertTree(root.Right)
	}
	return root
}

func invertTree2(root *TreeNode) *TreeNode {
	if root == nil {
		return root
	}
	stack := []*TreeNode{}
	stack = append(stack, root)
	for len(stack) > 0 {
		// pop the top the stack
		root := stack[len(stack) - 1]
		stack = stack[:len(stack) - 1]
		root.Left, root.Right = root.Right, root.Left
		if root.Left != nil {
			stack = append(stack, root.Left)
		}
		if root.Right != nil {
			stack = append(stack, root.Right)
		}
	}

	return root
}