# Iberia Broker Certificate

The iberia broker certificate is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia broker certificate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| broker ref | str | 16 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| created by | str | 12 |
| currency code | code | 3 |

Owner: Underwriting team.
