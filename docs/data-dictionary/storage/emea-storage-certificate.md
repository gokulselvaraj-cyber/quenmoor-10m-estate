# Emea Storage Certificate

Finance reconciles the emea storage certificate totals against the ledger at the end of each period.
Every change to a emea storage certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| storage ref | str | 16 |
| reserve amount | dec | 15 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| broker ref | str | 14 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |

Owner: Claims team.
