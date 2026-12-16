# Emea2Liability Deductible

The nightly batch picks up open emea2liability deductible records and carries them into the bordereau extract.
Finance reconciles the emea2liability deductible totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| liability ref | str | 16 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |

Owner: Claims team.
