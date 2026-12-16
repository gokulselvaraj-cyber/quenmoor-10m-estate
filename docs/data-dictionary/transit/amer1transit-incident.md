# Amer1Transit Incident

Finance reconciles the amer1transit incident totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1transit incident; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| transit ref | str | 12 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| container count | int | 5 |
| expiry date | date | 8 |

Owner: Claims team.
