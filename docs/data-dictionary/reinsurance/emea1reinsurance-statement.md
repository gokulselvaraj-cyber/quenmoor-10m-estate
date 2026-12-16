# Emea1Reinsurance Statement

The emea1reinsurance statement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a emea1reinsurance statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| reinsurance ref | str | 10 |
| country code | code | 2 |
| created by | str | 12 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| insured name | str | 60 |
| effective date | date | 8 |

Owner: Operations team.
