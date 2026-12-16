# Gulf1Offshore Reconciliation

Every change to a gulf1offshore reconciliation is written to the audit table with the user id and a timestamp.
Every change to a gulf1offshore reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| offshore ref | str | 12 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| priority | int | 3 |

Owner: Underwriting team.
