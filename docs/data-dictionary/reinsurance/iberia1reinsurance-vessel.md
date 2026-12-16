# Iberia1Reinsurance Vessel

The iberia1reinsurance vessel is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the iberia1reinsurance vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| reinsurance ref | str | 10 |
| sum insured | dec | 15 |
| created by | str | 12 |
| gross amount | dec | 15 |
| port of loading | str | 5 |
| remarks | str | 120 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| line count | int | 5 |
| net amount | dec | 15 |

Owner: Underwriting team.
