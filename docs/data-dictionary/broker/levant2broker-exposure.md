# Levant2Broker Exposure

Every change to a levant2broker exposure is written to the audit table with the user id and a timestamp.
Finance reconciles the levant2broker exposure totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| broker ref | str | 10 |
| insured name | str | 60 |
| priority | int | 3 |
| treaty ref | str | 12 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| created by | str | 12 |

Owner: Claims team.
