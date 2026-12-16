# Iberia1Inland Hold

Every change to a iberia1inland hold is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia1inland hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| inland ref | str | 12 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| rate pct | dec | 7 |
| priority | int | 3 |
| sum insured | dec | 15 |
| remarks | str | 120 |
| port of discharge | str | 5 |
| effective date | date | 8 |

Owner: Finance team.
