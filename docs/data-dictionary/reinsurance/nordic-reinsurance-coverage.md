# Nordic Reinsurance Coverage

Finance reconciles the nordic reinsurance coverage totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic reinsurance coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| reinsurance ref | str | 12 |
| created by | str | 12 |
| port of discharge | str | 5 |
| line count | int | 5 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| remarks | str | 120 |
| status code | code | 3 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
