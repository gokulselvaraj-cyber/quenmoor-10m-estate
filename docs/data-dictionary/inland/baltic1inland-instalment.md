# Baltic1Inland Instalment

Every change to a baltic1inland instalment is written to the audit table with the user id and a timestamp.
The baltic1inland instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| inland ref | str | 12 |
| quantity | int | 9 |
| status code | code | 3 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| port of loading | str | 5 |
| priority | int | 3 |
| expiry date | date | 8 |
| currency code | code | 3 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| reserve amount | dec | 15 |

Owner: Operations team.
