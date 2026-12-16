# Amer1Storage Quote

Every change to a amer1storage quote is written to the audit table with the user id and a timestamp.
Every change to a amer1storage quote is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| storage ref | str | 12 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| port of loading | str | 5 |
| line count | int | 5 |
| remarks | str | 120 |
| created ts | ts | 26 |
| priority | int | 3 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |

Owner: Claims team.
