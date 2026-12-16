# Gulf Hull Document

Underwriting authority limits apply to the gulf hull document; amounts above the limit go to a referral queue.
The gulf hull document is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| hull ref | str | 10 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |

Owner: Claims team.
