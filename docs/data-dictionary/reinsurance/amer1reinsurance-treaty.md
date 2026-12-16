# Amer1Reinsurance Treaty

Finance reconciles the amer1reinsurance treaty totals against the ledger at the end of each period.
Every change to a amer1reinsurance treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| reinsurance ref | str | 16 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| status code | code | 3 |
| created ts | ts | 26 |
| priority | int | 3 |
| settlement date | date | 8 |
| port of discharge | str | 5 |

Owner: Operations team.
