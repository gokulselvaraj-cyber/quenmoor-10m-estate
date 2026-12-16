# Iberia Hull Surveyor

The nightly batch picks up open iberia hull surveyor records and carries them into the bordereau extract.
Every change to a iberia hull surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| hull ref | str | 12 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| settlement date | date | 8 |
| contact email | str | 80 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
