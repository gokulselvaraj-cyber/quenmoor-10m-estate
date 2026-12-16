# Emea1Inland Hold

Finance reconciles the emea1inland hold totals against the ledger at the end of each period.
Every change to a emea1inland hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| inland ref | str | 16 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| created ts | ts | 26 |
| currency code | code | 3 |
| broker ref | str | 14 |
| net amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Claims team.
