# Amer1Project Cession

Finance reconciles the amer1project cession totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer1project cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| project ref | str | 16 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| currency code | code | 3 |
| line count | int | 5 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| port of discharge | str | 5 |

Owner: Reinsurance team.
