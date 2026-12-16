# Iberia Broker Warranty

The iberia broker warranty is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia broker warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| broker ref | str | 12 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| vessel name | str | 40 |
| created by | str | 12 |
| line count | int | 5 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| remarks | str | 120 |

Owner: Operations team.
