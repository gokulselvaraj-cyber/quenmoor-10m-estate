# Baltic1Transit Instalment

Every change to a baltic1transit instalment is written to the audit table with the user id and a timestamp.
The baltic1transit instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| transit ref | str | 16 |
| line count | int | 5 |
| status code | code | 3 |
| created ts | ts | 26 |
| country code | code | 2 |
| container count | int | 5 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |

Owner: Claims team.
