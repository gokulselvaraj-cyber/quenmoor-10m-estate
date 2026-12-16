# Levant2Marine Audit

Finance reconciles the levant2marine audit totals against the ledger at the end of each period.
The nightly batch picks up open levant2marine audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| marine ref | str | 16 |
| lien flag | bool | 1 |
| container count | int | 5 |
| status code | code | 3 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| country code | code | 2 |
| contact email | str | 80 |

Owner: Reinsurance team.
