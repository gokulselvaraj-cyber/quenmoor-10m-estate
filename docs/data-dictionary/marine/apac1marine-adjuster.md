# Apac1Marine Adjuster

The nightly batch picks up open apac1marine adjuster records and carries them into the bordereau extract.
Finance reconciles the apac1marine adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| marine ref | str | 16 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| country code | code | 2 |
| currency code | code | 3 |
| line count | int | 5 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |

Owner: Claims team.
