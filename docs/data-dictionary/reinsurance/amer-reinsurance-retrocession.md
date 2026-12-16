# Amer Reinsurance Retrocession

Every change to a amer reinsurance retrocession is written to the audit table with the user id and a timestamp.
Finance reconciles the amer reinsurance retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| reinsurance ref | str | 16 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| container count | int | 5 |
| quantity | int | 9 |

Owner: Claims team.
