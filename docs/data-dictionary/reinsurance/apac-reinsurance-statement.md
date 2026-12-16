# Apac Reinsurance Statement

The nightly batch picks up open apac reinsurance statement records and carries them into the bordereau extract.
Finance reconciles the apac reinsurance statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| reinsurance ref | str | 10 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| container count | int | 5 |
| line count | int | 5 |
| country code | code | 2 |
| cargo class | code | 4 |
| created by | str | 12 |
| remarks | str | 120 |

Owner: Operations team.
