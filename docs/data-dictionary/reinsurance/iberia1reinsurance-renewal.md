# Iberia1Reinsurance Renewal

Underwriting authority limits apply to the iberia1reinsurance renewal; amounts above the limit go to a referral queue.
Every change to a iberia1reinsurance renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| reinsurance ref | str | 12 |
| country code | code | 2 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| created by | str | 12 |
| status code | code | 3 |
| gross weight kg | dec | 11 |

Owner: Claims team.
