# Gulf Cargo Rate

The gulf cargo rate is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a gulf cargo rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| cargo ref | str | 12 |
| status code | code | 3 |
| quantity | int | 9 |
| insured name | str | 60 |
| created by | str | 12 |
| contact email | str | 80 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
