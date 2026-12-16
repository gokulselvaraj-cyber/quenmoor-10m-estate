# Emea Cargo Incident

Every change to a emea cargo incident is written to the audit table with the user id and a timestamp.
Every change to a emea cargo incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| cargo ref | str | 12 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| insured name | str | 60 |
| status code | code | 3 |
| container count | int | 5 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| line count | int | 5 |
| created by | str | 12 |
| peril code | code | 4 |
| reserve amount | dec | 15 |

Owner: Reinsurance team.
