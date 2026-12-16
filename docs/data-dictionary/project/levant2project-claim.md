# Levant2Project Claim

Every change to a levant2project claim is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2project claim totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| project ref | str | 16 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| peril code | code | 4 |
| country code | code | 2 |
| cancelled flag | bool | 1 |

Owner: Finance team.
