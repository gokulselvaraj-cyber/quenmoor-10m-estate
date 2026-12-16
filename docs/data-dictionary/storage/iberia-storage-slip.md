# Iberia Storage Slip

Finance reconciles the iberia storage slip totals against the ledger at the end of each period.
The nightly batch picks up open iberia storage slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| storage ref | str | 12 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| status code | code | 3 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| effective date | date | 8 |
| created by | str | 12 |
| cargo class | code | 4 |

Owner: Finance team.
