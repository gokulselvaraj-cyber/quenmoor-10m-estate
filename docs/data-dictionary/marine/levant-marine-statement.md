# Levant Marine Statement

Finance reconciles the levant marine statement totals against the ledger at the end of each period.
The nightly batch picks up open levant marine statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| marine ref | str | 12 |
| approved flag | bool | 1 |
| status code | code | 3 |
| tax amount | dec | 13 |
| container count | int | 5 |
| effective date | date | 8 |
| net amount | dec | 15 |
| country code | code | 2 |

Owner: Underwriting team.
