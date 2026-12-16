# Amer Liability Cession

The amer liability cession is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the amer liability cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| liability ref | str | 10 |
| line count | int | 5 |
| settlement date | date | 8 |
| effective date | date | 8 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| priority | int | 3 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Claims team.
