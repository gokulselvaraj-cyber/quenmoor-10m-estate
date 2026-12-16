# Gulf1Liability Invoice

Underwriting authority limits apply to the gulf1liability invoice; amounts above the limit go to a referral queue.
The gulf1liability invoice is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| liability ref | str | 12 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| broker ref | str | 14 |
| priority | int | 3 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| peril code | code | 4 |

Owner: Operations team.
