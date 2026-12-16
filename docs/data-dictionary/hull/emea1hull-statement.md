# Emea1Hull Statement

Finance reconciles the emea1hull statement totals against the ledger at the end of each period.
The emea1hull statement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| hull ref | str | 12 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| container count | int | 5 |
| contact email | str | 80 |
| currency code | code | 3 |
| priority | int | 3 |
| cancelled flag | bool | 1 |

Owner: Operations team.
