# Gulf1Hull Warranty

The nightly batch picks up open gulf1hull warranty records and carries them into the bordereau extract.
Finance reconciles the gulf1hull warranty totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| hull ref | str | 10 |
| port of loading | str | 5 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| container count | int | 5 |
| status code | code | 3 |
| broker ref | str | 14 |

Owner: Reinsurance team.
