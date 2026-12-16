# Amer1Fleet Certificate

Every change to a amer1fleet certificate is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1fleet certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| fleet ref | str | 10 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| status code | code | 3 |
| settlement date | date | 8 |
| effective date | date | 8 |
| remarks | str | 120 |

Owner: Claims team.
