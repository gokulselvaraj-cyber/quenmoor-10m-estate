# Baltic1Fleet Hold

Underwriting authority limits apply to the baltic1fleet hold; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1fleet hold records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| fleet ref | str | 16 |
| country code | code | 2 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
