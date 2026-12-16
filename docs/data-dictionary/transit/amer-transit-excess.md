# Amer Transit Excess

Every change to a amer transit excess is written to the audit table with the user id and a timestamp.
Finance reconciles the amer transit excess totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| transit ref | str | 12 |
| remarks | str | 120 |
| created ts | ts | 26 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| container count | int | 5 |

Owner: Claims team.
