# Nordic1Offshore Inspection

Underwriting authority limits apply to the nordic1offshore inspection; amounts above the limit go to a referral queue.
The nordic1offshore inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| offshore ref | str | 16 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| contact email | str | 80 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| insured name | str | 60 |

Owner: Operations team.
