# Marine Limit

The marine limit is created when the broker binds cover and is closed once the final settlement is posted.
The marine limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| marine ref | str | 10 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| vessel name | str | 40 |
| effective date | date | 8 |

Owner: Finance team.
