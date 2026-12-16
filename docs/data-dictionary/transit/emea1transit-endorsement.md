# Emea1Transit Endorsement

The emea1transit endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1transit endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| transit ref | str | 10 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| priority | int | 3 |
| container count | int | 5 |
| effective date | date | 8 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| voyage ref | str | 16 |

Owner: Claims team.
