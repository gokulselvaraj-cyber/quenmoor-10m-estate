# Levant2Cargo Hold

Every change to a levant2cargo hold is written to the audit table with the user id and a timestamp.
The levant2cargo hold is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| cargo ref | str | 12 |
| settlement date | date | 8 |
| created by | str | 12 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| contact email | str | 80 |
| gross amount | dec | 15 |

Owner: Underwriting team.
