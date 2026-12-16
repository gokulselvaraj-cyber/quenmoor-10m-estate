# Amer1Marine Adjuster

Finance reconciles the amer1marine adjuster totals against the ledger at the end of each period.
The nightly batch picks up open amer1marine adjuster records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| marine ref | str | 16 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| insured name | str | 60 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |

Owner: Reinsurance team.
