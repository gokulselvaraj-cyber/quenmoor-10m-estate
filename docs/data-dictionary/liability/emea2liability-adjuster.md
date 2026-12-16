# Emea2Liability Adjuster

The emea2liability adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2liability adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| liability ref | str | 16 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| effective date | date | 8 |
| expiry date | date | 8 |
| line count | int | 5 |
| insured name | str | 60 |
| surveyor ref | str | 12 |

Owner: Finance team.
