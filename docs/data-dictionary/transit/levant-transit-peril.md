# Levant Transit Peril

Finance reconciles the levant transit peril totals against the ledger at the end of each period.
Every change to a levant transit peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| transit ref | str | 10 |
| peril code | code | 4 |
| country code | code | 2 |
| priority | int | 3 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| line count | int | 5 |
| created by | str | 12 |
| expiry date | date | 8 |
| updated ts | ts | 26 |

Owner: Finance team.
