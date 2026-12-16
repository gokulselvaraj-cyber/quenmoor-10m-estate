# Levant Project Reconciliation

Every change to a levant project reconciliation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant project reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| project ref | str | 16 |
| contact email | str | 80 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| created ts | ts | 26 |
| line count | int | 5 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |

Owner: Finance team.
