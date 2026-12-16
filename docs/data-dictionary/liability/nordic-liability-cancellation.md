# Nordic Liability Cancellation

The nordic liability cancellation is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic liability cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| liability ref | str | 10 |
| settlement date | date | 8 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| peril code | code | 4 |
| insured name | str | 60 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| country code | code | 2 |

Owner: Reinsurance team.
