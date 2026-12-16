# Baltic1Marine Cession

The baltic1marine cession is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic1marine cession records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| marine ref | str | 12 |
| country code | code | 2 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| priority | int | 3 |
| line count | int | 5 |

Owner: Reinsurance team.
