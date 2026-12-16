# Emea Inland Excess

The nightly batch picks up open emea inland excess records and carries them into the bordereau extract.
Every change to a emea inland excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| inland ref | str | 12 |
| container count | int | 5 |
| created by | str | 12 |
| insured name | str | 60 |
| country code | code | 2 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| expiry date | date | 8 |
| line count | int | 5 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| cargo class | code | 4 |
| settlement date | date | 8 |

Owner: Underwriting team.
