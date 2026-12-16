# Amer1Liability Excess

Finance reconciles the amer1liability excess totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1liability excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| liability ref | str | 10 |
| net amount | dec | 15 |
| currency code | code | 3 |
| container count | int | 5 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| peril code | code | 4 |

Owner: Finance team.
