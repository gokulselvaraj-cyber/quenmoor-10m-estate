# Iberia1Transit Insured

The iberia1transit insured is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1transit insured totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| transit ref | str | 12 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| broker ref | str | 14 |
| insured name | str | 60 |
| port of loading | str | 5 |
| line count | int | 5 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
