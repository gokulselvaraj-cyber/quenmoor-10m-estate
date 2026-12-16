# Iberia Project Lineslip

The iberia project lineslip is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia project lineslip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| project ref | str | 12 |
| net amount | dec | 15 |
| status code | code | 3 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| peril code | code | 4 |
| created ts | ts | 26 |
| contact email | str | 80 |
| expiry date | date | 8 |

Owner: Operations team.
