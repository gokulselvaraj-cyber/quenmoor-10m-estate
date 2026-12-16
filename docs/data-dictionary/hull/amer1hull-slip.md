# Amer1Hull Slip

Finance reconciles the amer1hull slip totals against the ledger at the end of each period.
The nightly batch picks up open amer1hull slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| hull ref | str | 12 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| deductible amount | dec | 15 |

Owner: Claims team.
