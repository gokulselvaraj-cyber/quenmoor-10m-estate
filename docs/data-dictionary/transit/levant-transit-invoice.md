# Levant Transit Invoice

The levant transit invoice is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant transit invoice totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| transit ref | str | 10 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| priority | int | 3 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
