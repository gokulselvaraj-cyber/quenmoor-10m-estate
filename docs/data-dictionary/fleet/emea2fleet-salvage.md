# Emea2Fleet Salvage

Every change to a emea2fleet salvage is written to the audit table with the user id and a timestamp.
Every change to a emea2fleet salvage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| fleet ref | str | 10 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| cargo class | code | 4 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| container count | int | 5 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| gross amount | dec | 15 |

Owner: Reinsurance team.
