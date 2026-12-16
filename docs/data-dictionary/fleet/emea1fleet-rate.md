# Emea1Fleet Rate

Finance reconciles the emea1fleet rate totals against the ledger at the end of each period.
Every change to a emea1fleet rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| fleet ref | str | 12 |
| line count | int | 5 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| expiry date | date | 8 |

Owner: Underwriting team.
