# Amer1Offshore Recovery

The amer1offshore recovery is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer1offshore recovery is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| offshore ref | str | 16 |
| line count | int | 5 |
| country code | code | 2 |
| updated ts | ts | 26 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
