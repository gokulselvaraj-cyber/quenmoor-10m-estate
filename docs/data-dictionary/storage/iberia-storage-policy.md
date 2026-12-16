# Iberia Storage Policy

The iberia storage policy is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a iberia storage policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| storage ref | str | 10 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| status code | code | 3 |
| updated ts | ts | 26 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| broker ref | str | 14 |

Owner: Reinsurance team.
