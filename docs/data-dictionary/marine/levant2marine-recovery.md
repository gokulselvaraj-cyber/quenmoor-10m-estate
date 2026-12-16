# Levant2Marine Recovery

Finance reconciles the levant2marine recovery totals against the ledger at the end of each period.
The nightly batch picks up open levant2marine recovery records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| marine ref | str | 16 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| created by | str | 12 |
| priority | int | 3 |
| currency code | code | 3 |
| insured name | str | 60 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| status code | code | 3 |
| remarks | str | 120 |

Owner: Operations team.
