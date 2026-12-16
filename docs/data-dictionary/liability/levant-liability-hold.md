# Levant Liability Hold

The nightly batch picks up open levant liability hold records and carries them into the bordereau extract.
Every change to a levant liability hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| liability ref | str | 16 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| created by | str | 12 |
| quantity | int | 9 |
| container count | int | 5 |
| rate pct | dec | 7 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
