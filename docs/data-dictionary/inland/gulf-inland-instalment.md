# Gulf Inland Instalment

Underwriting authority limits apply to the gulf inland instalment; amounts above the limit go to a referral queue.
Finance reconciles the gulf inland instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| inland ref | str | 16 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| currency code | code | 3 |
| created by | str | 12 |
| line count | int | 5 |
| contact email | str | 80 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |

Owner: Claims team.
