# Levant Reinsurance Slip

Every change to a levant reinsurance slip is written to the audit table with the user id and a timestamp.
Finance reconciles the levant reinsurance slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| reinsurance ref | str | 10 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |

Owner: Operations team.
