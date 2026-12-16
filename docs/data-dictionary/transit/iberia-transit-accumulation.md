# Iberia Transit Accumulation

Finance reconciles the iberia transit accumulation totals against the ledger at the end of each period.
The nightly batch picks up open iberia transit accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| transit ref | str | 16 |
| sum insured | dec | 15 |
| country code | code | 2 |
| peril code | code | 4 |
| port of loading | str | 5 |
| quantity | int | 9 |
| line count | int | 5 |
| container count | int | 5 |
| tax amount | dec | 13 |
| expiry date | date | 8 |

Owner: Finance team.
