# Gulf1Broker Premium

Underwriting authority limits apply to the gulf1broker premium; amounts above the limit go to a referral queue.
Every change to a gulf1broker premium is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| broker ref | str | 12 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| vessel name | str | 40 |
| insured name | str | 60 |
| treaty ref | str | 12 |
| country code | code | 2 |
| settlement date | date | 8 |
| container count | int | 5 |
| quantity | int | 9 |

Owner: Operations team.
