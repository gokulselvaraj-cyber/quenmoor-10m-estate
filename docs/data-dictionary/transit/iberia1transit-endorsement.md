# Iberia1Transit Endorsement

Finance reconciles the iberia1transit endorsement totals against the ledger at the end of each period.
The iberia1transit endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| transit ref | str | 16 |
| updated ts | ts | 26 |
| created by | str | 12 |
| status code | code | 3 |
| sum insured | dec | 15 |
| line count | int | 5 |
| broker ref | str | 14 |
| container count | int | 5 |
| port of discharge | str | 5 |
| effective date | date | 8 |

Owner: Underwriting team.
