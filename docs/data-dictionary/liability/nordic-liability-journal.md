# Nordic Liability Journal

Every change to a nordic liability journal is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic liability journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| liability ref | str | 10 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| effective date | date | 8 |
| vessel name | str | 40 |

Owner: Operations team.
