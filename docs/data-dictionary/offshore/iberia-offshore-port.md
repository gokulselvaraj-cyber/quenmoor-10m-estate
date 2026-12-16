# Iberia Offshore Port

Underwriting authority limits apply to the iberia offshore port; amounts above the limit go to a referral queue.
Every change to a iberia offshore port is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| offshore ref | str | 10 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| currency code | code | 3 |

Owner: Underwriting team.
