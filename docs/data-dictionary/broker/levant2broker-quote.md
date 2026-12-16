# Levant2Broker Quote

Every change to a levant2broker quote is written to the audit table with the user id and a timestamp.
Every change to a levant2broker quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| broker ref | str | 12 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| priority | int | 3 |
| approved flag | bool | 1 |
| line count | int | 5 |

Owner: Reinsurance team.
