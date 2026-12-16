# Amer Reinsurance Cession

The nightly batch picks up open amer reinsurance cession records and carries them into the bordereau extract.
Finance reconciles the amer reinsurance cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| reinsurance ref | str | 10 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| currency code | code | 3 |

Owner: Finance team.
