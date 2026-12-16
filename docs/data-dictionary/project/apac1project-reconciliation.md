# Apac1Project Reconciliation

Every change to a apac1project reconciliation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1project reconciliation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| project ref | str | 16 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| status code | code | 3 |
| broker ref | str | 14 |
| vessel name | str | 40 |

Owner: Claims team.
