# Emea Broker Container

Finance reconciles the emea broker container totals against the ledger at the end of each period.
Every change to a emea broker container is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| broker ref | str | 16 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| insured name | str | 60 |
| created by | str | 12 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| contact email | str | 80 |
| created ts | ts | 26 |

Owner: Underwriting team.
