# Baltic Storage Lineslip

Every change to a baltic storage lineslip is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic storage lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| storage ref | str | 16 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| insured name | str | 60 |

Owner: Operations team.
