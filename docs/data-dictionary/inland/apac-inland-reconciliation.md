# Apac Inland Reconciliation

The nightly batch picks up open apac inland reconciliation records and carries them into the bordereau extract.
Every change to a apac inland reconciliation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| reconciliation no | str | 12 |
| inland ref | str | 12 |
| insured name | str | 60 |
| created ts | ts | 26 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| quantity | int | 9 |

Owner: Claims team.
