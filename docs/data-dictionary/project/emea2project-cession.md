# Emea2Project Cession

Every change to a emea2project cession is written to the audit table with the user id and a timestamp.
Finance reconciles the emea2project cession totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| project ref | str | 12 |
| priority | int | 3 |
| expiry date | date | 8 |
| quantity | int | 9 |
| vessel name | str | 40 |
| reserve amount | dec | 15 |
| port of discharge | str | 5 |
| broker ref | str | 14 |
| contact email | str | 80 |
| status code | code | 3 |

Owner: Claims team.
