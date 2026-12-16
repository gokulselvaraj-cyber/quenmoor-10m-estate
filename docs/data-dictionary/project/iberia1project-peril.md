# Iberia1Project Peril

Every change to a iberia1project peril is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the iberia1project peril; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| project ref | str | 16 |
| insured name | str | 60 |
| settlement date | date | 8 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| effective date | date | 8 |
| created ts | ts | 26 |
| peril code | code | 4 |
| broker ref | str | 14 |
| created by | str | 12 |
| status code | code | 3 |

Owner: Claims team.
