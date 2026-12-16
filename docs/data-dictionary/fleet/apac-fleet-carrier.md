# Apac Fleet Carrier

The apac fleet carrier is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac fleet carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| fleet ref | str | 10 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |

Owner: Operations team.
