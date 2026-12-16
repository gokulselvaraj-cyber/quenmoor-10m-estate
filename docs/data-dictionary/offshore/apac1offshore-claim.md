# Apac1Offshore Claim

Every change to a apac1offshore claim is written to the audit table with the user id and a timestamp.
The apac1offshore claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| offshore ref | str | 10 |
| port of discharge | str | 5 |
| status code | code | 3 |
| priority | int | 3 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| deductible amount | dec | 15 |

Owner: Claims team.
