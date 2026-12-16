# Emea2Cargo Retrocession

The emea2cargo retrocession is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2cargo retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| cargo ref | str | 16 |
| country code | code | 2 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| created by | str | 12 |

Owner: Reinsurance team.
