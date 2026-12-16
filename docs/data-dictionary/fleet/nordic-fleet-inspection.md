# Nordic Fleet Inspection

The nightly batch picks up open nordic fleet inspection records and carries them into the bordereau extract.
The nordic fleet inspection is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| inspection no | str | 12 |
| fleet ref | str | 12 |
| voyage ref | str | 16 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| peril code | code | 4 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| created by | str | 12 |

Owner: Claims team.
