# Gulf Liability Endorsement

Underwriting authority limits apply to the gulf liability endorsement; amounts above the limit go to a referral queue.
The gulf liability endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| liability ref | str | 12 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| country code | code | 2 |
| status code | code | 3 |
| updated ts | ts | 26 |

Owner: Finance team.
