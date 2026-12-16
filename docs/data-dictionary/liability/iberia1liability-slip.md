# Iberia1Liability Slip

The nightly batch picks up open iberia1liability slip records and carries them into the bordereau extract.
Finance reconciles the iberia1liability slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| liability ref | str | 16 |
| broker ref | str | 14 |
| expiry date | date | 8 |
| effective date | date | 8 |
| tax amount | dec | 13 |
| status code | code | 3 |
| quantity | int | 9 |
| line count | int | 5 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| container count | int | 5 |
| settlement date | date | 8 |

Owner: Reinsurance team.
