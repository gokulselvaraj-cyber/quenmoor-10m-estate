# Nordic Project Salvage

Underwriting authority limits apply to the nordic project salvage; amounts above the limit go to a referral queue.
Finance reconciles the nordic project salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| project ref | str | 12 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| country code | code | 2 |
| line count | int | 5 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |

Owner: Underwriting team.
