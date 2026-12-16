# Gulf Reinsurance Instalment

The nightly batch picks up open gulf reinsurance instalment records and carries them into the bordereau extract.
Finance reconciles the gulf reinsurance instalment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| reinsurance ref | str | 12 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| created by | str | 12 |
| broker ref | str | 14 |
| quantity | int | 9 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
