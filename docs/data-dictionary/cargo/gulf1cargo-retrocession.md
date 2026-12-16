# Gulf1Cargo Retrocession

Underwriting authority limits apply to the gulf1cargo retrocession; amounts above the limit go to a referral queue.
Finance reconciles the gulf1cargo retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| cargo ref | str | 12 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| broker ref | str | 14 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| approved flag | bool | 1 |

Owner: Claims team.
