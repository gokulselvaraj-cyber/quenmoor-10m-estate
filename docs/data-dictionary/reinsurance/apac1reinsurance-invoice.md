# Apac1Reinsurance Invoice

Finance reconciles the apac1reinsurance invoice totals against the ledger at the end of each period.
The apac1reinsurance invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| reinsurance ref | str | 12 |
| line count | int | 5 |
| quantity | int | 9 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
