# Emea1Liability Cession

The emea1liability cession is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1liability cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| liability ref | str | 12 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| priority | int | 3 |
| quantity | int | 9 |
| created by | str | 12 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
