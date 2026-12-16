# Cargo Excess

Every change to a cargo excess is written to the audit table with the user id and a timestamp.
The nightly batch picks up open cargo excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| cargo ref | str | 16 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
