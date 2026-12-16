# Gulf Storage Warranty

Finance reconciles the gulf storage warranty totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf storage warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| storage ref | str | 10 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| line count | int | 5 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| remarks | str | 120 |
| currency code | code | 3 |

Owner: Underwriting team.
