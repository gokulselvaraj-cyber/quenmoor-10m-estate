# Gulf Liability Incident

The gulf liability incident is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf liability incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| liability ref | str | 10 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| line count | int | 5 |
| status code | code | 3 |

Owner: Underwriting team.
