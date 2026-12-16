# Gulf Reinsurance Retrocession

Finance reconciles the gulf reinsurance retrocession totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf reinsurance retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| reinsurance ref | str | 10 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| status code | code | 3 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| cancelled flag | bool | 1 |

Owner: Operations team.
