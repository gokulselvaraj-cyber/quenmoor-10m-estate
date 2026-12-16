# Gulf Project Quote

Finance reconciles the gulf project quote totals against the ledger at the end of each period.
Underwriting authority limits apply to the gulf project quote; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| project ref | str | 10 |
| line count | int | 5 |
| settlement date | date | 8 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |

Owner: Finance team.
