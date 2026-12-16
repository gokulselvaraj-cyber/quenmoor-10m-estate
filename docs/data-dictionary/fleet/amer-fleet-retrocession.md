# Amer Fleet Retrocession

The nightly batch picks up open amer fleet retrocession records and carries them into the bordereau extract.
Finance reconciles the amer fleet retrocession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| fleet ref | str | 10 |
| container count | int | 5 |
| settlement date | date | 8 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| effective date | date | 8 |

Owner: Underwriting team.
