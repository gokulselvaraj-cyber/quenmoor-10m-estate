# Gulf1Inland Commission

Every change to a gulf1inland commission is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1inland commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| inland ref | str | 16 |
| port of loading | str | 5 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| created by | str | 12 |
| tax amount | dec | 13 |
| peril code | code | 4 |
| country code | code | 2 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |

Owner: Finance team.
