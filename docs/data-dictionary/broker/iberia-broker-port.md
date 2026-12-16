# Iberia Broker Port

The nightly batch picks up open iberia broker port records and carries them into the bordereau extract.
Finance reconciles the iberia broker port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| broker ref | str | 12 |
| container count | int | 5 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| created by | str | 12 |
| net amount | dec | 15 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| tax amount | dec | 13 |
| status code | code | 3 |

Owner: Operations team.
