# Levant2Offshore Slip

Finance reconciles the levant2offshore slip totals against the ledger at the end of each period.
The nightly batch picks up open levant2offshore slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| offshore ref | str | 12 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| settlement date | date | 8 |
| peril code | code | 4 |
| updated ts | ts | 26 |
| treaty ref | str | 12 |

Owner: Operations team.
