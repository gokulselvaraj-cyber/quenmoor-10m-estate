# Project Warranty

Finance reconciles the project warranty totals against the ledger at the end of each period.
Underwriting authority limits apply to the project warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| project ref | str | 12 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| status code | code | 3 |
| sum insured | dec | 15 |
| country code | code | 2 |
| contact email | str | 80 |
| settlement date | date | 8 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| line count | int | 5 |

Owner: Finance team.
