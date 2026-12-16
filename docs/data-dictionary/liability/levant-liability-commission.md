# Levant Liability Commission

The nightly batch picks up open levant liability commission records and carries them into the bordereau extract.
Finance reconciles the levant liability commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| liability ref | str | 16 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| insured name | str | 60 |
| contact email | str | 80 |
| remarks | str | 120 |

Owner: Finance team.
