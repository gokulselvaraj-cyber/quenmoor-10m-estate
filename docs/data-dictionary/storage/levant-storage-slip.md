# Levant Storage Slip

The nightly batch picks up open levant storage slip records and carries them into the bordereau extract.
Finance reconciles the levant storage slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| storage ref | str | 10 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| created ts | ts | 26 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| broker ref | str | 14 |

Owner: Underwriting team.
