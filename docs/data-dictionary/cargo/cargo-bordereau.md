# Cargo Bordereau

The nightly batch picks up open cargo bordereau records and carries them into the bordereau extract.
The cargo bordereau is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| cargo ref | str | 10 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
