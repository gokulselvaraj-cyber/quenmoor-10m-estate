# Apac1Liability Binder

Finance reconciles the apac1liability binder totals against the ledger at the end of each period.
The apac1liability binder is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| liability ref | str | 10 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |

Owner: Claims team.
