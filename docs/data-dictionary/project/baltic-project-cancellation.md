# Baltic Project Cancellation

The nightly batch picks up open baltic project cancellation records and carries them into the bordereau extract.
Every change to a baltic project cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| project ref | str | 10 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| expiry date | date | 8 |
| priority | int | 3 |
| currency code | code | 3 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
