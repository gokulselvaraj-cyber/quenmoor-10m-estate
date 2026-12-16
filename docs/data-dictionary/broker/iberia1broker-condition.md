# Iberia1Broker Condition

The nightly batch picks up open iberia1broker condition records and carries them into the bordereau extract.
Every change to a iberia1broker condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| broker ref | str | 10 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| priority | int | 3 |
| treaty ref | str | 12 |
| country code | code | 2 |
| container count | int | 5 |
| quantity | int | 9 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| vessel name | str | 40 |
| sum insured | dec | 15 |

Owner: Finance team.
