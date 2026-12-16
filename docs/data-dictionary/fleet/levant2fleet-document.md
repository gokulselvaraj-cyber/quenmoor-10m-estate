# Levant2Fleet Document

Every change to a levant2fleet document is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2fleet document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| fleet ref | str | 12 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| created by | str | 12 |
| effective date | date | 8 |
| broker ref | str | 14 |
| peril code | code | 4 |
| status code | code | 3 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
