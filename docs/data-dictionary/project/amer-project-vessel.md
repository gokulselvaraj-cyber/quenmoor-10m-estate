# Amer Project Vessel

Finance reconciles the amer project vessel totals against the ledger at the end of each period.
The nightly batch picks up open amer project vessel records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| project ref | str | 10 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |

Owner: Underwriting team.
