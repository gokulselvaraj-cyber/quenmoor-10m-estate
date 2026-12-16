# Gulf Project Referral

The nightly batch picks up open gulf project referral records and carries them into the bordereau extract.
The gulf project referral is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| project ref | str | 16 |
| rate pct | dec | 7 |
| container count | int | 5 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| vessel name | str | 40 |
| insured name | str | 60 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |

Owner: Operations team.
