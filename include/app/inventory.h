#ifndef INVENTORY_MANAGER_H
#define INVENTORY_MANAGER_H

#include "list/XArrayList.h"
#include "list/DLinkedList.h"
#include <sstream>
#include <string>
#include <iostream>
#include <iomanip>
#include <stdexcept>

using namespace std;

// -------------------- List1D --------------------
template <typename T>
class List1D
{
private:
    IList<T> *pList;

public:
    List1D();
    List1D(int num_elements);
    List1D(const T *array, int num_elements);
    List1D(const List1D<T> &other);
    List1D<T> &operator=(const List1D<T> &other);
    virtual ~List1D();
    // IList<IList<T> *> *getpList() const { return pList; }
    int size() const;
    T get(int index) const;
    void set(int index, T value);
    void add(const T &value);
    string toString() const;
    int indexOf(T item) const;
    friend ostream &operator<<(ostream &os, const List1D<T> &list){
        os << list.toString();
        return os;
    }
};

// -------------------- List2D --------------------
template <typename T>
class List2D
{
private:
    IList<IList<T> *> *pMatrix;

public:
    List2D();
    List2D(List1D<T> *array, int num_rows);
    List2D(const List2D<T> &other);
    List2D<T> &operator=(const List2D<T> &other);
    virtual ~List2D();
    // IList<IList<T> *> *getMatrix() const { return pMatrix; }
    int rows() const;
    void setRow(int rowIndex, const List1D<T> &row);
    T get(int rowIndex, int colIndex) const;
    List1D<T> getRow(int rowIndex) const;
    string toString() const;
    friend ostream &operator<<(ostream &os, const List2D<T> &matrix){
        os << matrix.toString();
        return os;
    }
};

struct InventoryAttribute
{
    string name;
    double value;
    InventoryAttribute() : name(""), value(0) {}
    InventoryAttribute(const string &name, double value) : name(name), value(value) {}
    string toString() const { return name + ": " + to_string(value); }
    bool operator==(const InventoryAttribute &other) const
    {
        return name == other.name && value == other.value;
    }
    bool operator!=(const InventoryAttribute &other) const
    {
        return !(*this == other);
    }
    friend ostream &operator<<(ostream &os, const InventoryAttribute &attribute)
    {
        os << attribute.toString();
        return os;
    }
};

// -------------------- InventoryManager --------------------
class InventoryManager
{
private:
    List2D<InventoryAttribute> attributesMatrix;
    List1D<string> productNames;
    List1D<int> quantities;
public:
    InventoryManager();
    InventoryManager(const List2D<InventoryAttribute> &matrix,
                     const List1D<string> &names,
                     const List1D<int> &quantities);
    InventoryManager(const InventoryManager &other);
    int size() const;
    List1D<InventoryAttribute> getProductAttributes(int index) const;
    string getProductName(int index) const;
    int getProductQuantity(int index) const;
    void updateQuantity(int index, int newQuantity);
    void addProduct(const List1D<InventoryAttribute> &attributes, const string &name, int quantity);
    void removeProduct(int index);

    List1D<string> query(string attributeName, const double &minValue,
                         const double &maxValue, int minQuantity, bool ascending) const;

    void removeDuplicates();

    static InventoryManager merge(const InventoryManager &inv1,
                                  const InventoryManager &inv2);

    void split(InventoryManager &section1,
               InventoryManager &section2,
               double ratio) const;

    List2D<InventoryAttribute> getAttributesMatrix() const;
    List1D<string> getProductNames() const;
    List1D<int> getQuantities() const;
    string toString() const;
};

// -------------------- List1D Method Definitions --------------------
template <typename T>
List1D<T>::List1D()
{
    // TODO
    pList = new XArrayList<T>();
}

template <typename T>
List1D<T>::List1D(int num_elements)
{
    // TODO
    pList = new XArrayList<T>();
    for (int i = 0; i < num_elements; i++)
    {
        pList->add(T());
    }
}

template <typename T>
List1D<T>::List1D(const T *array, int num_elements)
{
    // TODO
    pList = new XArrayList<T>();
    for (int i = 0; i < num_elements; i++)
    {
        pList->add(array[i]);
    }
}

// template <typename T>
// IList<IList<T> *> *List1D<T>::getpList() const
// {

//     return pList;
// }
template <typename T>
int List1D<T>::indexOf(T item) const
{
    for (int i = 0; i < pList->size(); i++)
    {
        if (pList->get(i) == item)
        {
            return i;
        }
    }
    return -1;
}

template <typename T>
List1D<T>::List1D(const List1D<T> &other)
{
    // TODO
    pList = new XArrayList<T>(*(dynamic_cast<XArrayList<T> *>(other.pList)));
}

template <typename T>
List1D<T> &List1D<T>::operator=(const List1D<T> &other)
{
    if (this != &other)
    {
        delete pList;
        pList = new XArrayList<T>(*(dynamic_cast<XArrayList<T> *>(other.pList)));
    }
    return *this;
}


template <typename T>
List1D<T>::~List1D()
{
    // TODO
    delete pList;
}

template <typename T>
int List1D<T>::size() const
{
    // TODO
    return pList->size();
}

template <typename T>
T List1D<T>::get(int index) const
{
    // TODO
    return pList->get(index);
}

template <typename T>
void List1D<T>::set(int index, T value)
{
    // TODO
    if (index == pList->size())
    {
        pList->add(value);
        return;
    }
    pList->removeAt(index);
    pList->add(index, value);
}

template <typename T>
void List1D<T>::add(const T &value)
{
    // TODO
    pList->add(value);
}

template <typename T>
string List1D<T>::toString() const
{
    // TODO
    return pList->toString();
}



// -------------------- List2D Method Definitions --------------------
template <typename T>
List2D<T>::List2D()
{
    // TODO
    pMatrix = new XArrayList<IList<T> *>();
}

template <typename T>
List2D<T>::List2D(List1D<T> *array, int num_rows)
{
    // TODO
    pMatrix = new XArrayList<IList<T> *>();
    for (int i = 0; i < num_rows; i++)
    {
        XArrayList<T> *new_row = new XArrayList<T>();
        for (int j = 0; j < array[i].size(); j++)
        {
            new_row->add(array[i].get(j));
        }
        pMatrix->add(new_row);
    }
}

template <typename T>
List2D<T>::List2D(const List2D<T> &other)
{
    // TODO
    pMatrix = new XArrayList<IList<T> *>();
    int r = other.rows();
    IList<T> *row = nullptr;
    for (int i = 0; i < r; i++)
    {
        row = other.pMatrix->get(i);
        IList<T> *copyRow = new XArrayList<T>(*(dynamic_cast<XArrayList<T> *>(row)));
        pMatrix->add(copyRow);
    }
}

template <typename T>
List2D<T> &List2D<T>::operator=(const List2D<T> &other)
{
    if (this != &other)
    {
        int idx = pMatrix->size();
        for (int i = 0; i < idx; i++)
        {
            delete pMatrix->get(i);
        }
        delete pMatrix;
        pMatrix = new XArrayList<IList<T> *>();
        int r = other.rows();
        for (int i = 0; i < r; i++)
        {
            IList<T> *row = other.pMatrix->get(i);
            IList<T> *copyRow = new XArrayList<T>(*(dynamic_cast<XArrayList<T> *>(row)));
            pMatrix->add(copyRow);
        }
    }
    return *this;
}

// template <typename T>
// IList<IList<T> *> *List2D<T>::getMatrix() const
// {
//     return pMatrix;
// }

template <typename T>
List2D<T>::~List2D()
{
    // TODO
    int r = pMatrix->size();
    for (int i = 0; i < r; i++)
    {
        delete pMatrix->get(i);
    }
    delete pMatrix;
}

template <typename T>
int List2D<T>::rows() const
{
    // TODO
    return pMatrix->size();
}

template <typename T>
void List2D<T>::setRow(int rowIndex, const List1D<T> &row)
{
    // TODO
    // IList<T> *rowList = new XArrayList<T>();
    // for (int i = 0; i < row.size(); i++)
    // {
    //     rowList->add(row.get(i));
    // }
    // if(rowIndex == pMatrix->size()){
    //     pMatrix->add(rowList);
    //     return;
    // }
    // T data = pMatrix->removeAt(rowIndex);
    // pMatrix->removeAt(rowIndex);
    // delete data;
    // pMatrix->add(rowIndex, rowList);
    IList<T> *rowList = new XArrayList<T>();
    for (int i = 0; i < row.size(); i++)
    {
        rowList->add(row.get(i));
    }
    if (rowIndex == pMatrix->size())
    {
        pMatrix->add(rowList);
        return;
    }
    IList<T> *data = pMatrix->removeAt(rowIndex);
    delete data;
    pMatrix->add(rowIndex, rowList);
}

template <typename T>
T List2D<T>::get(int rowIndex, int colIndex) const
{
    // TODO
    IList<T> *row = pMatrix->get(rowIndex);
    return row->get(colIndex);
}

template <typename T>
List1D<T> List2D<T>::getRow(int rowIndex) const
{
    // TODO
    List1D<T> row = List1D<T>();
    IList<T> *rowList = pMatrix->get(rowIndex);
    for (int i = 0; i < rowList->size(); i++)
    {
        row.add(rowList->get(i));
    }
    return row;
}

template <typename T>
string List2D<T>::toString() const
{
    // TODO
    stringstream ss;
    ss << "[";
    int r = rows();
    for (int i = 0; i < r; i++)
    {
        List1D<T> row = getRow(i);
        ss << row.toString();
        if (i < r - 1)
        {
            ss << ", ";
        }
    }
    ss << "]";
    return ss.str();
}
// // -------------------- InventoryManager Method Definitions --------------------

#include "app/inventory.h"
// // -------------------- InventoryManager Method Definitions --------------------

InventoryManager::InventoryManager()
{
    // TODO
    attributesMatrix = List2D<InventoryAttribute>();
    productNames = List1D<string>();
    quantities = List1D<int>();
}

InventoryManager::InventoryManager(const List2D<InventoryAttribute> &matrix,
                                   const List1D<string> &names,
                                   const List1D<int> &quantities)
{
    // TODO
    attributesMatrix = matrix;
    productNames = names;
    this->quantities = quantities;
}

InventoryManager::InventoryManager(const InventoryManager &other)
{
    // TODO
    if (this != &other)
    {
        attributesMatrix = other.attributesMatrix;
        productNames = other.productNames;
        quantities = other.quantities;
    }
}

int InventoryManager::size() const
{
    // TODO
    return productNames.size();
}

List1D<InventoryAttribute> InventoryManager::getProductAttributes(int index) const
{
    // TODO
    if (index < 0 || index > size() - 1)
    {
        throw std::out_of_range("Index is invalid!");
    }
    return attributesMatrix.getRow(index);
}

string InventoryManager::getProductName(int index) const
{
    // TODO
    try
    {
        if (index < 0 || index >= size())
            throw std::out_of_range("Index is invalid!");
        return productNames.get(index);
    }
    catch (const std::exception &)
    {
        throw std::out_of_range("Index is invalid!");
    }
}

int InventoryManager::getProductQuantity(int index) const
{
    // TODO
    try
    {
        if (index < 0 || index >= size())
            throw std::out_of_range("Index is invalid!");
        return quantities.get(index);
    }
    catch (const std::exception &)
    {
        throw std::out_of_range("Index is invalid!");
    }
}

void InventoryManager::updateQuantity(int index, int newQuantity)
{
    // TODO
    if (index < 0 || index > size())
    {
        throw std::out_of_range("Index is invalid!");
    }
    this->quantities.set(index, newQuantity);
}

void InventoryManager::addProduct(const List1D<InventoryAttribute> &attributes, const string &name, int quantity)
{
    // TODO
    attributesMatrix.setRow(attributesMatrix.rows(), attributes);
    productNames.add(name);
    quantities.add(quantity);
}

void InventoryManager::removeProduct(int index)
{
    // TODO
    if (index < 0 || index >= size())
        throw std::out_of_range("Index is invalid!");

    int total = size();
    List1D<string> newNames;
    List1D<int> newQuantities;
    List2D<InventoryAttribute> newAttrMatrix;
    for (int i = 0; i < total; i++)
    {
        if (i == index)
            continue;
        newNames.add(getProductName(i));
        newQuantities.add(getProductQuantity(i));
        newAttrMatrix.setRow(newAttrMatrix.rows(), attributesMatrix.getRow(i));
    }
    productNames = newNames;
    quantities = newQuantities;
    attributesMatrix = newAttrMatrix;
}

List1D<string> InventoryManager::query(string attributeName, const double &minValue,
                                       const double &maxValue, int minQuantity, bool ascending) const
{
    // TODO
    int n = size();
    List1D<string> result;
    List1D<double> heights;
    List1D<int> quantities;

    for (int i = 0; i < n; i++)
    {
        List1D<InventoryAttribute> attrs = getProductAttributes(i);
        bool found = false;
        double h = 0;
        for (int j = 0; j < attrs.size(); j++)
        {
            InventoryAttribute attr = attrs.get(j);
            if (attr.name == attributeName && attr.value >= minValue && attr.value <= maxValue)
            {
                found = true;
                h = attr.value;
                break;
            }
        }
        if (found && getProductQuantity(i) >= minQuantity)
        {
            result.add(getProductName(i));
            heights.add(h);
            quantities.add(getProductQuantity(i));
        }
    }

    for (int i = 1; i < result.size(); i++)
    {
        string keyName = result.get(i);
        double keyHeight = heights.get(i);
        int keyQuantity = quantities.get(i);
        int j = i - 1;
        while (j >= 0 &&
               (heights.get(j) > keyHeight ||
                (heights.get(j) == keyHeight && quantities.get(j) > keyQuantity)))
        {
            result.set(j + 1, result.get(j));
            heights.set(j + 1, heights.get(j));
            quantities.set(j + 1, quantities.get(j));
            j--;
        }
        result.set(j + 1, keyName);
        heights.set(j + 1, keyHeight);
        quantities.set(j + 1, keyQuantity);
    }

    if (!ascending)
    {
        List1D<string> rev;
        for (int i = result.size() - 1; i >= 0; i--)
        {
            rev.add(result.get(i));
        }
        return rev;
    }

    return result;
    // int n = size();
    // List1D<string> result;
    // List1D<double> keys; // to hold the matching attribute values

    // for (int i = 0; i < n; i++)
    // {
    //     List1D<InventoryAttribute> attrs = getProductAttributes(i);
    //     bool found = false;
    //     double keyVal = 0;
    //     for (int j = 0; j < attrs.size(); j++)
    //     {
    //         InventoryAttribute attr = attrs.get(j);
    //         if (attr.name == attributeName && attr.value >= minValue && attr.value <= maxValue)
    //         {
    //             found = true;
    //             keyVal = attr.value;
    //             break;
    //         }
    //     }
    //     if (found && getProductQuantity(i) >= minQuantity)
    //     {
    //         result.add(getProductName(i));
    //         keys.add(keyVal);
    //     }
    // }

    // // Insertion sort by composite key: first by key (attribute value), then by product name.
    // for (int i = 1; i < result.size(); i++)
    // {
    //     string keyName = result.get(i);
    //     double keyKey = keys.get(i);
    //     int j = i - 1;
    //     while (j >= 0 && (keys.get(j) > keyKey ||
    //                       (keys.get(j) == keyKey && result.get(j) > keyName)))
    //     {
    //         result.set(j + 1, result.get(j));
    //         keys.set(j + 1, keys.get(j));
    //         j--;
    //     }
    //     result.set(j + 1, keyName);
    //     keys.set(j + 1, keyKey);
    // }

    // if (!ascending)
    // {
    //     // Reverse the sorted result for descending order.
    //     List1D<string> rev;
    //     for (int i = result.size() - 1; i >= 0; i--)
    //     {
    //         rev.add(result.get(i));
    //     }
    //     return rev;
    // }

    // return result;
}

void InventoryManager::removeDuplicates()
{
    // TODO
    int n = size();
    if (n <= 1)
        return;
    bool *keep = new bool[n];
    for (int i = 0; i < n; i++)
        keep[i] = true;
    for (int i = 0; i < n; i++)
    {
        if (!keep[i])
            continue;
        for (int j = i + 1; j < n; j++)
        {
            if (keep[j] && getProductName(i) == getProductName(j))
            {
                updateQuantity(i, getProductQuantity(i) + getProductQuantity(j));
                keep[j] = false;
            }
        }
    }
    List1D<string> newProductNames;
    List1D<int> newQuantities;
    List2D<InventoryAttribute> newAttributesMatrix;
    for (int i = 0; i < n; i++)
    {
        if (keep[i])
        {
            newProductNames.add(getProductName(i));
            newQuantities.add(getProductQuantity(i));
            newAttributesMatrix.setRow(newProductNames.size() - 1, attributesMatrix.getRow(i));
        }
    }
    delete[] keep;
    productNames = newProductNames;
    quantities = newQuantities;
    attributesMatrix = newAttributesMatrix;
}

InventoryManager InventoryManager::merge(const InventoryManager &inv1, const InventoryManager &inv2)
{
    // InventoryManager merged = inv1;
    // int n2 = inv2.size();
    // for (int i = 0; i < n2; i++)
    // {
    //     string name = inv2.getProductName(i);
    //     int pos = merged.productNames.indexOf(name);
    //     if (pos != -1)
    //     {
    //         merged.updateQuantity(pos, merged.getProductQuantity(pos) + inv2.getProductQuantity(i));
    //     }
    //     else
    //     {
    //         merged.addProduct(inv2.getProductAttributes(i), name, inv2.getProductQuantity(i));
    //     }
    // }
    // return merged;
    InventoryManager merged = inv1;
    int n2 = inv2.size();
    for (int i = 0; i < n2; i++)
    {
        merged.addProduct(inv2.getProductAttributes(i), inv2.getProductName(i), inv2.getProductQuantity(i));
    }
    return merged;
}

void InventoryManager::split(InventoryManager &section1, InventoryManager &section2, double ratio) const
{
    int total = size();
    int sec1Count = (int)(total * ratio + 0.999999999999);
    section1 = InventoryManager();
    section2 = InventoryManager();
    for (int i = 0; i < total; i++)
    {
        if (i < sec1Count)
            section1.addProduct(getProductAttributes(i), getProductName(i), getProductQuantity(i));
        else
            section2.addProduct(getProductAttributes(i), getProductName(i), getProductQuantity(i));
    }
}
List2D<InventoryAttribute> InventoryManager::getAttributesMatrix() const
{
    // TODO
    return this->attributesMatrix;
}

List1D<string> InventoryManager::getProductNames() const
{
    // TODO
    return this->productNames;
}

List1D<int> InventoryManager::getQuantities() const
{
    // TODO
    return this->quantities;
}

string InventoryManager::toString() const
{
    // TODO
    stringstream ss;
    ss << "InventoryManager[\n";
    ss << "  AttributesMatrix: " << attributesMatrix.toString();
    ss << ",\n";
    ss << "  ProductNames: " << productNames.toString();
    ss << ",\n";
    ss << "  Quantities: " << quantities.toString() << "\n";
    ss << "]";
    return ss.str();
}
#endif
// -------------------- InventoryManager Method Definitions --------------------
