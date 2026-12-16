# Apac Offshore Journal

Every change to a apac offshore journal is written to the audit table with the user id and a timestamp.
Finance reconciles the apac offshore journal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| offshore ref | str | 16 |
| container count | int | 5 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| effective date | date | 8 |
| country code | code | 2 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| port of loading | str | 5 |
| gross amount | dec | 15 |

Owner: Operations team.
