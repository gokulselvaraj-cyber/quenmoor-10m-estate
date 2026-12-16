# Iberia Storage Condition

The nightly batch picks up open iberia storage condition records and carries them into the bordereau extract.
Finance reconciles the iberia storage condition totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| storage ref | str | 16 |
| created ts | ts | 26 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| remarks | str | 120 |
| status code | code | 3 |
| line count | int | 5 |
| country code | code | 2 |
| created by | str | 12 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| container count | int | 5 |

Owner: Operations team.
