# Iberia Hull Lineslip

Every change to a iberia hull lineslip is written to the audit table with the user id and a timestamp.
The iberia hull lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| hull ref | str | 10 |
| line count | int | 5 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| country code | code | 2 |
| created by | str | 12 |
| priority | int | 3 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| reserve amount | dec | 15 |

Owner: Operations team.
