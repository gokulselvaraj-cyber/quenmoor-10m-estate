# Baltic Cargo Coverage

Every change to a baltic cargo coverage is written to the audit table with the user id and a timestamp.
Every change to a baltic cargo coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| cargo ref | str | 10 |
| created ts | ts | 26 |
| country code | code | 2 |
| contact email | str | 80 |
| container count | int | 5 |
| vessel name | str | 40 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| cargo class | code | 4 |
| sum insured | dec | 15 |

Owner: Claims team.
