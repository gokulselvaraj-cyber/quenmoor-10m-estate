# Baltic Hull Audit

The baltic hull audit is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic hull audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| hull ref | str | 10 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| cargo class | code | 4 |
| effective date | date | 8 |
| line count | int | 5 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |

Owner: Finance team.
