# Emea2Hull Port

Finance reconciles the emea2hull port totals against the ledger at the end of each period.
The nightly batch picks up open emea2hull port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| hull ref | str | 16 |
| status code | code | 3 |
| expiry date | date | 8 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| line count | int | 5 |

Owner: Claims team.
