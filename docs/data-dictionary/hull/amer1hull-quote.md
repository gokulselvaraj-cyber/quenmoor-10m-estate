# Amer1Hull Quote

Underwriting authority limits apply to the amer1hull quote; amounts above the limit go to a referral queue.
Every change to a amer1hull quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| hull ref | str | 10 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| container count | int | 5 |
| created ts | ts | 26 |

Owner: Finance team.
