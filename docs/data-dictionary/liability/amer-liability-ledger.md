# Amer Liability Ledger

Finance reconciles the amer liability ledger totals against the ledger at the end of each period.
Every change to a amer liability ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| liability ref | str | 12 |
| voyage ref | str | 16 |
| currency code | code | 3 |
| priority | int | 3 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |

Owner: Claims team.
