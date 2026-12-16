# Amer Hull Premium

Every change to a amer hull premium is written to the audit table with the user id and a timestamp.
Finance reconciles the amer hull premium totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| hull ref | str | 16 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| container count | int | 5 |
| line count | int | 5 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| status code | code | 3 |

Owner: Claims team.
