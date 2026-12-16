# Amer Hull Commission

The amer hull commission is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a amer hull commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| hull ref | str | 10 |
| country code | code | 2 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| container count | int | 5 |
| quantity | int | 9 |
| vessel name | str | 40 |
| priority | int | 3 |
| peril code | code | 4 |

Owner: Reinsurance team.
