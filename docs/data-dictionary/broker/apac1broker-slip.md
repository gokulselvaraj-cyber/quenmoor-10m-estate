# Apac1Broker Slip

The nightly batch picks up open apac1broker slip records and carries them into the bordereau extract.
Finance reconciles the apac1broker slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| broker ref | str | 12 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| cargo class | code | 4 |
| priority | int | 3 |
| created ts | ts | 26 |
| status code | code | 3 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| country code | code | 2 |
| insured name | str | 60 |

Owner: Underwriting team.
