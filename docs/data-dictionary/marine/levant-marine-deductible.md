# Levant Marine Deductible

The nightly batch picks up open levant marine deductible records and carries them into the bordereau extract.
Every change to a levant marine deductible is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| marine ref | str | 10 |
| rate pct | dec | 7 |
| created ts | ts | 26 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |
| created by | str | 12 |
| gross amount | dec | 15 |

Owner: Operations team.
