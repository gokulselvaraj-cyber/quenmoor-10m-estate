# Amer Project Slip

Finance reconciles the amer project slip totals against the ledger at the end of each period.
The nightly batch picks up open amer project slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| project ref | str | 12 |
| created by | str | 12 |
| country code | code | 2 |
| priority | int | 3 |
| approved flag | bool | 1 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| peril code | code | 4 |
| settlement date | date | 8 |
| line count | int | 5 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| updated ts | ts | 26 |

Owner: Underwriting team.
