# Emea1Offshore Adjuster

Finance reconciles the emea1offshore adjuster totals against the ledger at the end of each period.
Every change to a emea1offshore adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| offshore ref | str | 12 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| line count | int | 5 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| status code | code | 3 |
| created by | str | 12 |
| remarks | str | 120 |
| updated ts | ts | 26 |

Owner: Finance team.
