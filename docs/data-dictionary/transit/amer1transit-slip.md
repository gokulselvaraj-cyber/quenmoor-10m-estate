# Amer1Transit Slip

Underwriting authority limits apply to the amer1transit slip; amounts above the limit go to a referral queue.
Finance reconciles the amer1transit slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| transit ref | str | 12 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| quantity | int | 9 |
| remarks | str | 120 |

Owner: Finance team.
