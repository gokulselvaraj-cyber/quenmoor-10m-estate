# Iberia1Offshore Rate

Finance reconciles the iberia1offshore rate totals against the ledger at the end of each period.
The nightly batch picks up open iberia1offshore rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| offshore ref | str | 16 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| line count | int | 5 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Finance team.
