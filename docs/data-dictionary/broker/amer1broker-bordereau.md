# Amer1Broker Bordereau

Every change to a amer1broker bordereau is written to the audit table with the user id and a timestamp.
Finance reconciles the amer1broker bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| broker ref | str | 16 |
| country code | code | 2 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| priority | int | 3 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |

Owner: Reinsurance team.
