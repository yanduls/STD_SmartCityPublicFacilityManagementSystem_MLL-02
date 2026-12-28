#include "smartcity.h"

void createTree(TreeFasilitas &T) {
    T.root = NULL;
}

bool isEmptyTree(TreeFasilitas T) {
    return T.root == NULL;
}

adrBST alokasiBST(adrFasilitas F) {
    adrBST node = new elmBST;
    node->fasilitas = F;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void insertBST(adrBST &root, adrBST node) {
    if (root == NULL) {
        root = node;
    } else if (node->fasilitas->info.idFasilitas < root->fasilitas->info.idFasilitas) {
        insertBST(root->left, node);
    } else if (node->fasilitas->info.idFasilitas > root->fasilitas->info.idFasilitas) {
        insertBST(root->right, node);
    }
}

adrFasilitas searchBST(adrBST root, string id) {
    if (root == NULL) {
        return NULL;
    }
    if (id == root->fasilitas->info.idFasilitas) {
        return root->fasilitas;
    }
    if (id < root->fasilitas->info.idFasilitas) {
        return searchBST(root->left, id);
    }
    return searchBST(root->right, id);
}

adrBST findMinBST(adrBST root) {
    adrBST P = root;
    while (P != NULL && P->left != NULL) {
        P = P->left;
    }
    return P;
}

void deleteBST(adrBST &root, string id) {
    if (root == NULL) {
        return;
    }
    if (id < root->fasilitas->info.idFasilitas) {
        deleteBST(root->left, id);
    } else if (id > root->fasilitas->info.idFasilitas) {
        deleteBST(root->right, id);
    } else {
        if (root->left == NULL && root->right == NULL) {
            delete root;
            root = NULL;
        } else if (root->left == NULL) {
            adrBST hapus = root;
            root = root->right;
            delete hapus;
        } else if (root->right == NULL) {
            adrBST hapus = root;
            root = root->left;
            delete hapus;
        } else {
            adrBST minNode = findMinBST(root->right);
            root->fasilitas = minNode->fasilitas;
            deleteBST(root->right, minNode->fasilitas->info.idFasilitas);
        }
    }
}

void inOrderBST(adrBST root, int &no) {
    if (root != NULL) {
        inOrderBST(root->left, no);
        cout << no << ". ";
        printInfoFasilitas(root->fasilitas);
        no++;
        inOrderBST(root->right, no);
    }
}

void showAllFasilitasBST(TreeFasilitas T) {
    if (isEmptyTree(T)) {
        cout << "(Belum ada data fasilitas)" << endl;
    } else {
        int no = 1;
        inOrderBST(T.root, no);
    }
}

void destroyTree(adrBST &root) {
    if (root != NULL) {
        destroyTree(root->left);
        destroyTree(root->right);
        delete root;
        root = NULL;
    }
}
