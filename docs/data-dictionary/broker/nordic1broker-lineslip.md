# Nordic1Broker Lineslip

Every change to a nordic1broker lineslip is written to the audit table with the user id and a timestamp.
Every change to a nordic1broker lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| broker ref | str | 10 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| quantity | int | 9 |
| created ts | ts | 26 |
| created by | str | 12 |
| sum insured | dec | 15 |

Owner: Operations team.
