# Emea2Hull Salvage

Finance reconciles the emea2hull salvage totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2hull salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| hull ref | str | 12 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| line count | int | 5 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
