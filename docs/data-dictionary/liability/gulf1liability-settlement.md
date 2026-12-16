# Gulf1Liability Settlement

Underwriting authority limits apply to the gulf1liability settlement; amounts above the limit go to a referral queue.
Finance reconciles the gulf1liability settlement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| liability ref | str | 16 |
| insured name | str | 60 |
| vessel name | str | 40 |
| created by | str | 12 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Finance team.
