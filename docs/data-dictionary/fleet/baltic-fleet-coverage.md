# Baltic Fleet Coverage

Underwriting authority limits apply to the baltic fleet coverage; amounts above the limit go to a referral queue.
The baltic fleet coverage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| fleet ref | str | 16 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| priority | int | 3 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |

Owner: Finance team.
