# Apac1Liability Manifest

Finance reconciles the apac1liability manifest totals against the ledger at the end of each period.
The nightly batch picks up open apac1liability manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| liability ref | str | 10 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| effective date | date | 8 |
| settlement date | date | 8 |
| country code | code | 2 |

Owner: Underwriting team.
