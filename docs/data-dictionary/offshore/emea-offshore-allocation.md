# Emea Offshore Allocation

Underwriting authority limits apply to the emea offshore allocation; amounts above the limit go to a referral queue.
Finance reconciles the emea offshore allocation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| offshore ref | str | 16 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| created by | str | 12 |
| quantity | int | 9 |
| effective date | date | 8 |

Owner: Reinsurance team.
