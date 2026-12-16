# Levant Transit Cession

Finance reconciles the levant transit cession totals against the ledger at the end of each period.
The nightly batch picks up open levant transit cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| transit ref | str | 16 |
| created by | str | 12 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| vessel name | str | 40 |
| priority | int | 3 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |

Owner: Operations team.
