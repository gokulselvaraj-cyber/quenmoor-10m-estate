# Amer1Storage Manifest

Finance reconciles the amer1storage manifest totals against the ledger at the end of each period.
The amer1storage manifest is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| storage ref | str | 16 |
| created by | str | 12 |
| container count | int | 5 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| priority | int | 3 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| remarks | str | 120 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| settlement date | date | 8 |

Owner: Finance team.
