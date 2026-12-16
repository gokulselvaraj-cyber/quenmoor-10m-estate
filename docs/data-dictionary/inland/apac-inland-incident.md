# Apac Inland Incident

Every change to a apac inland incident is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac inland incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| inland ref | str | 12 |
| tax amount | dec | 13 |
| line count | int | 5 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| remarks | str | 120 |
| created ts | ts | 26 |
| port of loading | str | 5 |
| container count | int | 5 |
| cargo class | code | 4 |
| status code | code | 3 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
