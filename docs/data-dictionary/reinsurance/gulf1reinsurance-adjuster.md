# Gulf1Reinsurance Adjuster

Finance reconciles the gulf1reinsurance adjuster totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf1reinsurance adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| reinsurance ref | str | 16 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| quantity | int | 9 |
| expiry date | date | 8 |
| created by | str | 12 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
