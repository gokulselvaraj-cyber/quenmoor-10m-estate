# Baltic1Marine Peril

Every change to a baltic1marine peril is written to the audit table with the user id and a timestamp.
Every change to a baltic1marine peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| marine ref | str | 10 |
| container count | int | 5 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| created by | str | 12 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| currency code | code | 3 |
| net amount | dec | 15 |
| quantity | int | 9 |

Owner: Underwriting team.
