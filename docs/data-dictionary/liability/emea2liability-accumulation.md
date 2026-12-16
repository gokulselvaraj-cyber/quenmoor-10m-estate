# Emea2Liability Accumulation

The emea2liability accumulation is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea2liability accumulation totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| liability ref | str | 10 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |
| net amount | dec | 15 |

Owner: Underwriting team.
