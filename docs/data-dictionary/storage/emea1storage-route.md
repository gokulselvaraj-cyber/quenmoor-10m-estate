# Emea1Storage Route

Every change to a emea1storage route is written to the audit table with the user id and a timestamp.
Finance reconciles the emea1storage route totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| storage ref | str | 10 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| settlement date | date | 8 |

Owner: Underwriting team.
