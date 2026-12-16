# Levant Offshore Lineslip

Finance reconciles the levant offshore lineslip totals against the ledger at the end of each period.
Every change to a levant offshore lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| offshore ref | str | 10 |
| country code | code | 2 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| container count | int | 5 |

Owner: Underwriting team.
