# Emea Storage Incident

Every change to a emea storage incident is written to the audit table with the user id and a timestamp.
Every change to a emea storage incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| storage ref | str | 10 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
