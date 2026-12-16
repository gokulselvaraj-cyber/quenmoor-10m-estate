# Emea1Offshore Treaty

Finance reconciles the emea1offshore treaty totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea1offshore treaty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| offshore ref | str | 16 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| created ts | ts | 26 |
| country code | code | 2 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
