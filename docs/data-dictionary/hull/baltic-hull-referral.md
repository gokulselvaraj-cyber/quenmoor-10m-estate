# Baltic Hull Referral

Finance reconciles the baltic hull referral totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic hull referral; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| hull ref | str | 12 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| remarks | str | 120 |
| vessel name | str | 40 |

Owner: Claims team.
