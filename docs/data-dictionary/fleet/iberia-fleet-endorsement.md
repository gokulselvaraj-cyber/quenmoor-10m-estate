# Iberia Fleet Endorsement

The nightly batch picks up open iberia fleet endorsement records and carries them into the bordereau extract.
The iberia fleet endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| fleet ref | str | 16 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| cargo class | code | 4 |
| priority | int | 3 |
| created by | str | 12 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |

Owner: Operations team.
