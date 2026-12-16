# Nordic Broker Route

Every change to a nordic broker route is written to the audit table with the user id and a timestamp.
Every change to a nordic broker route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| broker ref | str | 10 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| line count | int | 5 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
