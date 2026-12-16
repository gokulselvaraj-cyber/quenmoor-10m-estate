# Iberia1Storage Cancellation

Underwriting authority limits apply to the iberia1storage cancellation; amounts above the limit go to a referral queue.
Every change to a iberia1storage cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| storage ref | str | 12 |
| priority | int | 3 |
| expiry date | date | 8 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| gross amount | dec | 15 |

Owner: Operations team.
