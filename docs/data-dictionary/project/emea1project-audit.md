# Emea1Project Audit

Finance reconciles the emea1project audit totals against the ledger at the end of each period.
Every change to a emea1project audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| project ref | str | 16 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| lien flag | bool | 1 |
| created by | str | 12 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |

Owner: Finance team.
