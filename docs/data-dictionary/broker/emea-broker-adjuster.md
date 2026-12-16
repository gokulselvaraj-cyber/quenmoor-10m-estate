# Emea Broker Adjuster

The nightly batch picks up open emea broker adjuster records and carries them into the bordereau extract.
Finance reconciles the emea broker adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| broker ref | str | 12 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| sum insured | dec | 15 |
| status code | code | 3 |
| currency code | code | 3 |
| priority | int | 3 |
| insured name | str | 60 |
| remarks | str | 120 |
| quantity | int | 9 |
| voyage ref | str | 16 |

Owner: Finance team.
