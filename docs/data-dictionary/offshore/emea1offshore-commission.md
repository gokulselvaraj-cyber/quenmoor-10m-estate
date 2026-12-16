# Emea1Offshore Commission

Every change to a emea1offshore commission is written to the audit table with the user id and a timestamp.
The emea1offshore commission is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| offshore ref | str | 10 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| lien flag | bool | 1 |
| container count | int | 5 |
| country code | code | 2 |
| contact email | str | 80 |
| remarks | str | 120 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| updated ts | ts | 26 |

Owner: Claims team.
