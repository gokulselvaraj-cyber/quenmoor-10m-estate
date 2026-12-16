# Baltic1Storage Bordereau

Underwriting authority limits apply to the baltic1storage bordereau; amounts above the limit go to a referral queue.
Finance reconciles the baltic1storage bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| storage ref | str | 16 |
| remarks | str | 120 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| created ts | ts | 26 |

Owner: Claims team.
