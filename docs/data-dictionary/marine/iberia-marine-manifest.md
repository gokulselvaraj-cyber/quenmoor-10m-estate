# Iberia Marine Manifest

The nightly batch picks up open iberia marine manifest records and carries them into the bordereau extract.
Finance reconciles the iberia marine manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| marine ref | str | 16 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| effective date | date | 8 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| container count | int | 5 |
| line count | int | 5 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| status code | code | 3 |

Owner: Operations team.
