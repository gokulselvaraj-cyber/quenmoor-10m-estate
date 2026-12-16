# Apac1Reinsurance Quote

Every change to a apac1reinsurance quote is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1reinsurance quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| reinsurance ref | str | 16 |
| effective date | date | 8 |
| net amount | dec | 15 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| created by | str | 12 |
| port of loading | str | 5 |
| insured name | str | 60 |
| peril code | code | 4 |

Owner: Finance team.
