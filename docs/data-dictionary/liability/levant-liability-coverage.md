# Levant Liability Coverage

The nightly batch picks up open levant liability coverage records and carries them into the bordereau extract.
Finance reconciles the levant liability coverage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| liability ref | str | 12 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| sum insured | dec | 15 |

Owner: Underwriting team.
