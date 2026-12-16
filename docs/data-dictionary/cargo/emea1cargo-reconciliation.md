# Emea1Cargo Reconciliation

The nightly batch picks up open emea1cargo reconciliation records and carries them into the bordereau extract.
Every change to a emea1cargo reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| cargo ref | str | 10 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| priority | int | 3 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| line count | int | 5 |
| vessel name | str | 40 |
| quantity | int | 9 |

Owner: Finance team.
