# Emea Liability Vessel

Finance reconciles the emea liability vessel totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea liability vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| liability ref | str | 16 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| container count | int | 5 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| expiry date | date | 8 |

Owner: Reinsurance team.
