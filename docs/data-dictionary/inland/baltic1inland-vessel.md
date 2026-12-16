# Baltic1Inland Vessel

The baltic1inland vessel is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic1inland vessel is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| inland ref | str | 12 |
| peril code | code | 4 |
| country code | code | 2 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| insured name | str | 60 |
| currency code | code | 3 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
