# Levant2Cargo Referral

The nightly batch picks up open levant2cargo referral records and carries them into the bordereau extract.
The levant2cargo referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| cargo ref | str | 16 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |

Owner: Operations team.
