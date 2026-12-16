# Apac1Liability Voyage

The apac1liability voyage is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac1liability voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| liability ref | str | 12 |
| insured name | str | 60 |
| quantity | int | 9 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| currency code | code | 3 |
| remarks | str | 120 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
