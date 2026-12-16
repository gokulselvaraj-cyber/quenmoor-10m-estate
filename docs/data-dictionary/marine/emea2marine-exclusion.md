# Emea2Marine Exclusion

Every change to a emea2marine exclusion is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2marine exclusion totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| marine ref | str | 12 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| line count | int | 5 |
| quantity | int | 9 |
| priority | int | 3 |

Owner: Claims team.
