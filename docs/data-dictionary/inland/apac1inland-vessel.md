# Apac1Inland Vessel

Every change to a apac1inland vessel is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1inland vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| inland ref | str | 12 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| settlement date | date | 8 |

Owner: Operations team.
