# Apac Project Manifest

The apac project manifest is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the apac project manifest totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| project ref | str | 16 |
| country code | code | 2 |
| status code | code | 3 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| created by | str | 12 |
| vessel name | str | 40 |
| port of loading | str | 5 |

Owner: Claims team.
