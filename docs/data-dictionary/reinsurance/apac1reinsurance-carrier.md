# Apac1Reinsurance Carrier

The nightly batch picks up open apac1reinsurance carrier records and carries them into the bordereau extract.
Every change to a apac1reinsurance carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| reinsurance ref | str | 10 |
| tax amount | dec | 13 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| created by | str | 12 |
| sum insured | dec | 15 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| updated ts | ts | 26 |

Owner: Finance team.
