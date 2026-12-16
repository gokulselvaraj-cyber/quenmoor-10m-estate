# Baltic1Project Reserve

Every change to a baltic1project reserve is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1project reserve; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| project ref | str | 10 |
| currency code | code | 3 |
| settlement date | date | 8 |
| line count | int | 5 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| created by | str | 12 |

Owner: Finance team.
