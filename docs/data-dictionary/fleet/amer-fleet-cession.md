# Amer Fleet Cession

Every change to a amer fleet cession is written to the audit table with the user id and a timestamp.
Every change to a amer fleet cession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| fleet ref | str | 16 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| status code | code | 3 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| line count | int | 5 |
| net amount | dec | 15 |
| insured name | str | 60 |
| peril code | code | 4 |

Owner: Finance team.
