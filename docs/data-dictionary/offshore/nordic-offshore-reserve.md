# Nordic Offshore Reserve

Every change to a nordic offshore reserve is written to the audit table with the user id and a timestamp.
The nordic offshore reserve is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| offshore ref | str | 12 |
| line count | int | 5 |
| priority | int | 3 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| status code | code | 3 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| created by | str | 12 |

Owner: Reinsurance team.
