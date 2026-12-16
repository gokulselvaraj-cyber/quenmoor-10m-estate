# Inland Hold

Finance reconciles the inland hold totals against the ledger at the end of each period.
Every change to a inland hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| inland ref | str | 16 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| remarks | str | 120 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |

Owner: Reinsurance team.
