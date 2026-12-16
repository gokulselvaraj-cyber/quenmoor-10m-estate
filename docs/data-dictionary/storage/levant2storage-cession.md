# Levant2Storage Cession

The nightly batch picks up open levant2storage cession records and carries them into the bordereau extract.
The levant2storage cession is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| storage ref | str | 10 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| priority | int | 3 |
| status code | code | 3 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| quantity | int | 9 |
| peril code | code | 4 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
