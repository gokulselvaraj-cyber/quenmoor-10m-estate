# Emea2Inland Incident

Every change to a emea2inland incident is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2inland incident totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| inland ref | str | 12 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| status code | code | 3 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| priority | int | 3 |

Owner: Reinsurance team.
