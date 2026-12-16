# Iberia1Liability Ledger

Finance reconciles the iberia1liability ledger totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia1liability ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| liability ref | str | 10 |
| net amount | dec | 15 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| cargo class | code | 4 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| peril code | code | 4 |

Owner: Reinsurance team.
