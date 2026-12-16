# Amer Project Ledger

Finance reconciles the amer project ledger totals against the ledger at the end of each period.
Every change to a amer project ledger is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| project ref | str | 16 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| priority | int | 3 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Underwriting team.
