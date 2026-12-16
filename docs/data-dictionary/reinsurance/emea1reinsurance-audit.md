# Emea1Reinsurance Audit

Every change to a emea1reinsurance audit is written to the audit table with the user id and a timestamp.
The emea1reinsurance audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| reinsurance ref | str | 10 |
| line count | int | 5 |
| country code | code | 2 |
| currency code | code | 3 |
| vessel name | str | 40 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |

Owner: Claims team.
