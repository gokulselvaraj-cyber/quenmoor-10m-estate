# Emea1Storage Endorsement

The emea1storage endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1storage endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| storage ref | str | 12 |
| vessel name | str | 40 |
| line count | int | 5 |
| created by | str | 12 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| tax amount | dec | 13 |

Owner: Operations team.
