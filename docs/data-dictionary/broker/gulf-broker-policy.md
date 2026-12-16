# Gulf Broker Policy

Underwriting authority limits apply to the gulf broker policy; amounts above the limit go to a referral queue.
Every change to a gulf broker policy is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| broker ref | str | 16 |
| created ts | ts | 26 |
| settlement date | date | 8 |
| status code | code | 3 |
| created by | str | 12 |
| gross amount | dec | 15 |
| country code | code | 2 |
| currency code | code | 3 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |

Owner: Operations team.
