# Gulf Transit Cancellation

Every change to a gulf transit cancellation is written to the audit table with the user id and a timestamp.
The gulf transit cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| transit ref | str | 16 |
| status code | code | 3 |
| updated ts | ts | 26 |
| line count | int | 5 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| insured name | str | 60 |

Owner: Reinsurance team.
