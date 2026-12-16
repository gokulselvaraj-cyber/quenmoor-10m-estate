# Iberia1Broker Statement

Finance reconciles the iberia1broker statement totals against the ledger at the end of each period.
The nightly batch picks up open iberia1broker statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| broker ref | str | 10 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| line count | int | 5 |
| peril code | code | 4 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| effective date | date | 8 |
| cargo class | code | 4 |

Owner: Operations team.
