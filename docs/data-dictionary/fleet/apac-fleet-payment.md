# Apac Fleet Payment

Finance reconciles the apac fleet payment totals against the ledger at the end of each period.
The nightly batch picks up open apac fleet payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| fleet ref | str | 16 |
| deductible amount | dec | 15 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| priority | int | 3 |

Owner: Finance team.
