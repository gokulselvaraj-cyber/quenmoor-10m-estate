# Apac1Marine Renewal

Finance reconciles the apac1marine renewal totals against the ledger at the end of each period.
The nightly batch picks up open apac1marine renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| marine ref | str | 10 |
| broker ref | str | 14 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| port of loading | str | 5 |

Owner: Finance team.
