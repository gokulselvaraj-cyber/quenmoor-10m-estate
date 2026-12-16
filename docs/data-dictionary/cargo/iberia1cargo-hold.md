# Iberia1Cargo Hold

Every change to a iberia1cargo hold is written to the audit table with the user id and a timestamp.
Every change to a iberia1cargo hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| cargo ref | str | 12 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| line count | int | 5 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| created by | str | 12 |
| peril code | code | 4 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
