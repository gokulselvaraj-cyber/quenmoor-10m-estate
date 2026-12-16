# Amer Liability Excess

Finance reconciles the amer liability excess totals against the ledger at the end of each period.
The nightly batch picks up open amer liability excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| liability ref | str | 10 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| line count | int | 5 |
| effective date | date | 8 |
| net amount | dec | 15 |
| status code | code | 3 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| voyage ref | str | 16 |

Owner: Underwriting team.
