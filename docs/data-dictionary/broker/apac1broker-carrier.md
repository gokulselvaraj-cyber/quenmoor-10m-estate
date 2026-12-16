# Apac1Broker Carrier

The nightly batch picks up open apac1broker carrier records and carries them into the bordereau extract.
Finance reconciles the apac1broker carrier totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| broker ref | str | 10 |
| line count | int | 5 |
| currency code | code | 3 |
| created by | str | 12 |
| cargo class | code | 4 |
| remarks | str | 120 |
| priority | int | 3 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| status code | code | 3 |
| created ts | ts | 26 |
| quantity | int | 9 |

Owner: Underwriting team.
