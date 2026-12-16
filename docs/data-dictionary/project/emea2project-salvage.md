# Emea2Project Salvage

Every change to a emea2project salvage is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2project salvage totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| project ref | str | 12 |
| treaty ref | str | 12 |
| net amount | dec | 15 |
| created by | str | 12 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| contact email | str | 80 |
| port of loading | str | 5 |

Owner: Operations team.
