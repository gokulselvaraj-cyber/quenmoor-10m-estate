# Iberia Liability Adjuster

The iberia liability adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia liability adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| liability ref | str | 10 |
| effective date | date | 8 |
| port of loading | str | 5 |
| insured name | str | 60 |
| contact email | str | 80 |
| container count | int | 5 |
| currency code | code | 3 |
| quantity | int | 9 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| remarks | str | 120 |

Owner: Claims team.
