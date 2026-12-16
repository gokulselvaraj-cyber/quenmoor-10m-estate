# Nordic Project Tariff

Finance reconciles the nordic project tariff totals against the ledger at the end of each period.
The nightly batch picks up open nordic project tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| project ref | str | 12 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| reserve amount | dec | 15 |

Owner: Claims team.
