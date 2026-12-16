# Amer Marine Endorsement

Every change to a amer marine endorsement is written to the audit table with the user id and a timestamp.
Finance reconciles the amer marine endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| marine ref | str | 16 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| broker ref | str | 14 |
| remarks | str | 120 |
| net amount | dec | 15 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |

Owner: Claims team.
