# Levant2Storage Audit

The levant2storage audit is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the levant2storage audit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| storage ref | str | 16 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| quantity | int | 9 |
| insured name | str | 60 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Reinsurance team.
