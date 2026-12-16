# Amer1Reinsurance Retrocession

Underwriting authority limits apply to the amer1reinsurance retrocession; amounts above the limit go to a referral queue.
Finance reconciles the amer1reinsurance retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| reinsurance ref | str | 10 |
| treaty ref | str | 12 |
| line count | int | 5 |
| net amount | dec | 15 |
| quantity | int | 9 |
| broker ref | str | 14 |
| created by | str | 12 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| cargo class | code | 4 |

Owner: Underwriting team.
