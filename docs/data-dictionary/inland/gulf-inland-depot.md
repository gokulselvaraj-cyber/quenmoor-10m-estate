# Gulf Inland Depot

Every change to a gulf inland depot is written to the audit table with the user id and a timestamp.
The gulf inland depot is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| inland ref | str | 16 |
| created by | str | 12 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
