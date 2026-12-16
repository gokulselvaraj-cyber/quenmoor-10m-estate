# Iberia1Broker Port

The iberia1broker port is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1broker port totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| broker ref | str | 12 |
| priority | int | 3 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| container count | int | 5 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| country code | code | 2 |

Owner: Reinsurance team.
