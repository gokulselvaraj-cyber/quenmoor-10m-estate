# Gulf1Storage Voyage

The gulf1storage voyage is created when the broker binds cover and is closed once the final settlement is posted.
Finance reconciles the gulf1storage voyage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| storage ref | str | 10 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| effective date | date | 8 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| line count | int | 5 |
| created by | str | 12 |
| settlement date | date | 8 |

Owner: Underwriting team.
