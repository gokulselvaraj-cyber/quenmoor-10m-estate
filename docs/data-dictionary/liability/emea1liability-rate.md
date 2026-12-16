# Emea1Liability Rate

The emea1liability rate is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the emea1liability rate totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| liability ref | str | 10 |
| effective date | date | 8 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| status code | code | 3 |
| container count | int | 5 |
| gross amount | dec | 15 |
| line count | int | 5 |
| priority | int | 3 |
| sum insured | dec | 15 |

Owner: Underwriting team.
