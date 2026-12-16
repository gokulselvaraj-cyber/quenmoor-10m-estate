# Nordic1Storage Adjuster

The nordic1storage adjuster is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1storage adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| storage ref | str | 16 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| vessel name | str | 40 |
| country code | code | 2 |
| line count | int | 5 |

Owner: Operations team.
