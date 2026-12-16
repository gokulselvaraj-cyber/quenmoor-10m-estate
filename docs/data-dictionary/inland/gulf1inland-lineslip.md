# Gulf1Inland Lineslip

Underwriting authority limits apply to the gulf1inland lineslip; amounts above the limit go to a referral queue.
The gulf1inland lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| inland ref | str | 16 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| effective date | date | 8 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |

Owner: Operations team.
