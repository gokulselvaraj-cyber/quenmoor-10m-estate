# Baltic Transit Commission

Every change to a baltic transit commission is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic transit commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| transit ref | str | 16 |
| country code | code | 2 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| port of loading | str | 5 |

Owner: Operations team.
