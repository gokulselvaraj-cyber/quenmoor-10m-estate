# Nordic1Liability Bordereau

The nordic1liability bordereau is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1liability bordereau; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| liability ref | str | 16 |
| insured name | str | 60 |
| created by | str | 12 |
| line count | int | 5 |
| broker ref | str | 14 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| peril code | code | 4 |
| surveyor ref | str | 12 |

Owner: Operations team.
