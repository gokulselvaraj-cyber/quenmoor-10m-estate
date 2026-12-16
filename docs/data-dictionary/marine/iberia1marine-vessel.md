# Iberia1Marine Vessel

The nightly batch picks up open iberia1marine vessel records and carries them into the bordereau extract.
Finance reconciles the iberia1marine vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| marine ref | str | 10 |
| settlement date | date | 8 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| expiry date | date | 8 |
| country code | code | 2 |
| approved flag | bool | 1 |
| line count | int | 5 |
| port of loading | str | 5 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| quantity | int | 9 |

Owner: Underwriting team.
