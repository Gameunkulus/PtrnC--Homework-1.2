#pragma once

#include <vector>
#include <map>
#include <string>

using namespace std;

class SqlSelectQueryBuilder {

public:

	SqlSelectQueryBuilder& AddColumn(string columnName)
	{
		if (columnNamesIsEmpty)
		{
			columnNames = columnName;
			columnNamesIsEmpty = false;
		}
		else
		{
			columnNames = ", " + columnName;
		}
		return *this;

	};

	SqlSelectQueryBuilder& AddFrom(string tableName)
	{
		this->tableName = tableName;
		return *this;
	};

	SqlSelectQueryBuilder& AddWhere(string columnName, string value)
	{
		if (whereConditionIsOne)
		{
			whereCondition += columnName + "=" + value;
			whereConditionIsOne = false;
		}
		else
		{
			whereCondition += " AND " + columnName + "=" + value;
		}
		return *this;
	};

	SqlSelectQueryBuilder& AddWhere(const map<string, string>& keyValue) noexcept
	{
		for (const auto& i : keyValue) {
			if (whereConditionIsOne)
			{
				whereCondition += i.first + "=" + i.second;
				whereConditionIsOne = false;
			}
			else
			{
				whereCondition += " AND " + i.first + "=" + i.second;
			}
		}
		return *this;
	};

	SqlSelectQueryBuilder& AddColumns(const vector<string> columns) noexcept {
		for (const auto i : columns)
		{
			if (columnNamesIsEmpty)
			{
				columnNames = i;
				columnNamesIsEmpty = false;
			}
			else
			{
				columnNames += ", " + i;
			}
		}
		return *this;
	};

	string BuildQuery()
	{
		buildQuery = "SELECT";
		buildQuery += " " + columnNames + " FROM " + tableName + " WHERE " + whereCondition + ";";
		return buildQuery;
	};

private:
	string columnNames = "*";
	bool columnNamesIsEmpty = true;

	string tableName = "";

	string whereCondition = "";
	bool whereConditionIsOne = true;

	string buildQuery = "\"SELECT";

};