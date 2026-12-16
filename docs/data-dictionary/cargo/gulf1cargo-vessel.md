# Gulf1Cargo Vessel

Every change to a gulf1cargo vessel is written to the audit table with the user id and a timestamp.
The gulf1cargo vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| cargo ref | str | 12 |
| country code | code | 2 |
| vessel name | str | 40 |
| currency code | code | 3 |
| line count | int | 5 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| port of loading | str | 5 |

Owner: Finance team.
