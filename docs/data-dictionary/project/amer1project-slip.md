# Amer1Project Slip

Underwriting authority limits apply to the amer1project slip; amounts above the limit go to a referral queue.
Every change to a amer1project slip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| project ref | str | 12 |
| updated ts | ts | 26 |
| container count | int | 5 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| cargo class | code | 4 |

Owner: Underwriting team.
