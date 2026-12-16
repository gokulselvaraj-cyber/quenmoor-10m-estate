# Gulf1Inland Warranty

Underwriting authority limits apply to the gulf1inland warranty; amounts above the limit go to a referral queue.
The gulf1inland warranty is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| inland ref | str | 12 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| line count | int | 5 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| rate pct | dec | 7 |

Owner: Finance team.
