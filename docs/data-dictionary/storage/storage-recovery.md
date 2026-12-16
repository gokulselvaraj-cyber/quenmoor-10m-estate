# Storage Recovery

The nightly batch picks up open storage recovery records and carries them into the bordereau extract.
The storage recovery is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| storage ref | str | 16 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| country code | code | 2 |
| port of discharge | str | 5 |
| container count | int | 5 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| insured name | str | 60 |
| created by | str | 12 |

Owner: Finance team.
