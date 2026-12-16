# Iberia Storage Limit

Finance reconciles the iberia storage limit totals against the ledger at the end of each period.
Underwriting authority limits apply to the iberia storage limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| storage ref | str | 12 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Claims team.
