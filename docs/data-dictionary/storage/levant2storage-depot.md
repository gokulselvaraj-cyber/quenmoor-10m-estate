# Levant2Storage Depot

Every change to a levant2storage depot is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2storage depot totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| storage ref | str | 16 |
| contact email | str | 80 |
| country code | code | 2 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| container count | int | 5 |
| updated ts | ts | 26 |

Owner: Underwriting team.
