# Nordic Fleet Endorsement

The nightly batch picks up open nordic fleet endorsement records and carries them into the bordereau extract.
The nordic fleet endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| fleet ref | str | 12 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |

Owner: Claims team.
