# Amer Reinsurance Commission

Finance reconciles the amer reinsurance commission totals against the ledger at the end of each period.
The nightly batch picks up open amer reinsurance commission records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| reinsurance ref | str | 10 |
| net amount | dec | 15 |
| priority | int | 3 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| line count | int | 5 |

Owner: Operations team.
