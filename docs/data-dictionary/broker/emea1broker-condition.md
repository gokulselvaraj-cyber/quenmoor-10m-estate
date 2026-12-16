# Emea1Broker Condition

The nightly batch picks up open emea1broker condition records and carries them into the bordereau extract.
Every change to a emea1broker condition is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| condition no | str | 12 |
| broker ref | str | 10 |
| voyage ref | str | 16 |
| created by | str | 12 |
| line count | int | 5 |
| settlement date | date | 8 |
| effective date | date | 8 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| quantity | int | 9 |
| currency code | code | 3 |

Owner: Finance team.
