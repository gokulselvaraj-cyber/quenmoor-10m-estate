# Nordic Reinsurance Incident

Underwriting authority limits apply to the nordic reinsurance incident; amounts above the limit go to a referral queue.
Every change to a nordic reinsurance incident is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| reinsurance ref | str | 10 |
| expiry date | date | 8 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| remarks | str | 120 |
| vessel name | str | 40 |

Owner: Underwriting team.
