# Amer1Reinsurance Incident

Every change to a amer1reinsurance incident is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer1reinsurance incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| reinsurance ref | str | 16 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| contact email | str | 80 |
| line count | int | 5 |
| cargo class | code | 4 |
| priority | int | 3 |
| country code | code | 2 |

Owner: Underwriting team.
