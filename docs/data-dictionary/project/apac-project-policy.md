# Apac Project Policy

Finance reconciles the apac project policy totals against the ledger at the end of each period.
The nightly batch picks up open apac project policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| project ref | str | 12 |
| contact email | str | 80 |
| net amount | dec | 15 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| approved flag | bool | 1 |
| container count | int | 5 |
| settlement date | date | 8 |

Owner: Operations team.
