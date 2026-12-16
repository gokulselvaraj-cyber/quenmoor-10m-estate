# Emea Transit Endorsement

Every change to a emea transit endorsement is written to the audit table with the user id and a timestamp.
Finance reconciles the emea transit endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| transit ref | str | 10 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| remarks | str | 120 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| broker ref | str | 14 |

Owner: Operations team.
