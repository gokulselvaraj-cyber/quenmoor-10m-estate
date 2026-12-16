# Gulf1Hull Endorsement

Every change to a gulf1hull endorsement is written to the audit table with the user id and a timestamp.
Finance reconciles the gulf1hull endorsement totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| hull ref | str | 10 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Operations team.
