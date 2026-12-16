# Gulf Transit Commission

The gulf transit commission is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf transit commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| transit ref | str | 16 |
| country code | code | 2 |
| remarks | str | 120 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| quantity | int | 9 |
| created by | str | 12 |
| contact email | str | 80 |

Owner: Claims team.
