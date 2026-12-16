# Levant Project Document

Underwriting authority limits apply to the levant project document; amounts above the limit go to a referral queue.
Finance reconciles the levant project document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| project ref | str | 16 |
| container count | int | 5 |
| expiry date | date | 8 |
| country code | code | 2 |
| broker ref | str | 14 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| created by | str | 12 |

Owner: Operations team.
