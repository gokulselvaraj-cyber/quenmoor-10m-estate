# Iberia1Hull Hold

The nightly batch picks up open iberia1hull hold records and carries them into the bordereau extract.
Every change to a iberia1hull hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| hull ref | str | 16 |
| created ts | ts | 26 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| container count | int | 5 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| line count | int | 5 |
| port of discharge | str | 5 |

Owner: Operations team.
