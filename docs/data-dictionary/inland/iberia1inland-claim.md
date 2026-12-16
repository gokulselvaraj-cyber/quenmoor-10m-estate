# Iberia1Inland Claim

Underwriting authority limits apply to the iberia1inland claim; amounts above the limit go to a referral queue.
Every change to a iberia1inland claim is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| inland ref | str | 12 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| status code | code | 3 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| expiry date | date | 8 |

Owner: Operations team.
