# Apac1Broker Statement

Every change to a apac1broker statement is written to the audit table with the user id and a timestamp.
Finance reconciles the apac1broker statement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| broker ref | str | 10 |
| container count | int | 5 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
