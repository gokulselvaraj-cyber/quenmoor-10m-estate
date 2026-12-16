# Nordic1Reinsurance Manifest

Every change to a nordic1reinsurance manifest is written to the audit table with the user id and a timestamp.
Every change to a nordic1reinsurance manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| reinsurance ref | str | 10 |
| insured name | str | 60 |
| created ts | ts | 26 |
| country code | code | 2 |
| port of discharge | str | 5 |
| container count | int | 5 |
| quantity | int | 9 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| vessel name | str | 40 |

Owner: Finance team.
