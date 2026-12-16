# Levant2Reinsurance Adjuster

The nightly batch picks up open levant2reinsurance adjuster records and carries them into the bordereau extract.
Finance reconciles the levant2reinsurance adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| reinsurance ref | str | 12 |
| net amount | dec | 15 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |

Owner: Finance team.
