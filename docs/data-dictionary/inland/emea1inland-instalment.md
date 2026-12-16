# Emea1Inland Instalment

Finance reconciles the emea1inland instalment totals against the ledger at the end of each period.
The emea1inland instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| inland ref | str | 10 |
| sum insured | dec | 15 |
| quantity | int | 9 |
| line count | int | 5 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |

Owner: Claims team.
