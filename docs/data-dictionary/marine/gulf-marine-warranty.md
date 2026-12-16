# Gulf Marine Warranty

Finance reconciles the gulf marine warranty totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf marine warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| marine ref | str | 10 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |

Owner: Finance team.
