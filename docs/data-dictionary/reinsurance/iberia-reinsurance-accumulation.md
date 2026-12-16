# Iberia Reinsurance Accumulation

Finance reconciles the iberia reinsurance accumulation totals against the ledger at the end of each period.
The nightly batch picks up open iberia reinsurance accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| reinsurance ref | str | 16 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| settlement date | date | 8 |
| effective date | date | 8 |
| status code | code | 3 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Operations team.
