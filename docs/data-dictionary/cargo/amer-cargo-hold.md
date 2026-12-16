# Amer Cargo Hold

Finance reconciles the amer cargo hold totals against the ledger at the end of each period.
Every change to a amer cargo hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| cargo ref | str | 12 |
| quantity | int | 9 |
| country code | code | 2 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |

Owner: Finance team.
