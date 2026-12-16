# Apac Transit Excess

Finance reconciles the apac transit excess totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac transit excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| transit ref | str | 16 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Finance team.
