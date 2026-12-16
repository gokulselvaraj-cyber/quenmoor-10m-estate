# Amer1Storage Insured

Finance reconciles the amer1storage insured totals against the ledger at the end of each period.
Every change to a amer1storage insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| storage ref | str | 16 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| container count | int | 5 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| created ts | ts | 26 |

Owner: Underwriting team.
