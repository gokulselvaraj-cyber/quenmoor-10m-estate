# Gulf Fleet Surveyor

Underwriting authority limits apply to the gulf fleet surveyor; amounts above the limit go to a referral queue.
The gulf fleet surveyor is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| fleet ref | str | 12 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| line count | int | 5 |
| insured name | str | 60 |
| cargo class | code | 4 |
| peril code | code | 4 |

Owner: Operations team.
