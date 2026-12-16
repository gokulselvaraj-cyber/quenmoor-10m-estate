# Apac1Storage Depot

Underwriting authority limits apply to the apac1storage depot; amounts above the limit go to a referral queue.
Finance reconciles the apac1storage depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| storage ref | str | 16 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| peril code | code | 4 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
