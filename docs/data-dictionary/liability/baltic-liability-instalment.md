# Baltic Liability Instalment

Finance reconciles the baltic liability instalment totals against the ledger at the end of each period.
The baltic liability instalment is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| liability ref | str | 16 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| net amount | dec | 15 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| line count | int | 5 |

Owner: Underwriting team.
