# Amer1Marine Accumulation

Finance reconciles the amer1marine accumulation totals against the ledger at the end of each period.
The nightly batch picks up open amer1marine accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| marine ref | str | 10 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| peril code | code | 4 |
| status code | code | 3 |
| port of loading | str | 5 |

Owner: Reinsurance team.
