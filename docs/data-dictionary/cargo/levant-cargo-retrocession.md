# Levant Cargo Retrocession

The nightly batch picks up open levant cargo retrocession records and carries them into the bordereau extract.
Finance reconciles the levant cargo retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| cargo ref | str | 12 |
| effective date | date | 8 |
| expiry date | date | 8 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| gross weight kg | dec | 11 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
