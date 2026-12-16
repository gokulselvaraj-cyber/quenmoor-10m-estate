# Apac1Inland Reconciliation

The nightly batch picks up open apac1inland reconciliation records and carries them into the bordereau extract.
The apac1inland reconciliation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| inland ref | str | 12 |
| net amount | dec | 15 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| container count | int | 5 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| contact email | str | 80 |

Owner: Reinsurance team.
