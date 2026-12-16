# Nordic1Storage Cancellation

Underwriting authority limits apply to the nordic1storage cancellation; amounts above the limit go to a referral queue.
Every change to a nordic1storage cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| storage ref | str | 10 |
| port of loading | str | 5 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| priority | int | 3 |
| expiry date | date | 8 |

Owner: Operations team.
