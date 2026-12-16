# Gulf Storage Recovery

Finance reconciles the gulf storage recovery totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf storage recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| storage ref | str | 16 |
| vessel name | str | 40 |
| peril code | code | 4 |
| cargo class | code | 4 |
| status code | code | 3 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |

Owner: Finance team.
