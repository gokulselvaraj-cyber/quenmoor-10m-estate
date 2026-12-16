# Levant Reinsurance Cancellation

Finance reconciles the levant reinsurance cancellation totals against the ledger at the end of each period.
The levant reinsurance cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| reinsurance ref | str | 10 |
| priority | int | 3 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| effective date | date | 8 |

Owner: Claims team.
