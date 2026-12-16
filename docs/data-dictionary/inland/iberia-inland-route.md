# Iberia Inland Route

Finance reconciles the iberia inland route totals against the ledger at the end of each period.
Every change to a iberia inland route is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| inland ref | str | 16 |
| lien flag | bool | 1 |
| priority | int | 3 |
| broker ref | str | 14 |
| country code | code | 2 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Claims team.
