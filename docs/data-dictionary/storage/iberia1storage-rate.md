# Iberia1Storage Rate

Finance reconciles the iberia1storage rate totals against the ledger at the end of each period.
The nightly batch picks up open iberia1storage rate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| storage ref | str | 16 |
| vessel name | str | 40 |
| remarks | str | 120 |
| created ts | ts | 26 |
| line count | int | 5 |
| peril code | code | 4 |
| quantity | int | 9 |
| contact email | str | 80 |
| net amount | dec | 15 |
| expiry date | date | 8 |

Owner: Finance team.
