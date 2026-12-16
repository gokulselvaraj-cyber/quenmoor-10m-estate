# Emea1Project Binder

Finance reconciles the emea1project binder totals against the ledger at the end of each period.
The nightly batch picks up open emea1project binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| project ref | str | 12 |
| settlement date | date | 8 |
| contact email | str | 80 |
| remarks | str | 120 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| created by | str | 12 |
| container count | int | 5 |
| status code | code | 3 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| port of loading | str | 5 |

Owner: Finance team.
