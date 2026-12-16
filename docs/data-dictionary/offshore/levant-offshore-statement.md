# Levant Offshore Statement

The nightly batch picks up open levant offshore statement records and carries them into the bordereau extract.
Every change to a levant offshore statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| offshore ref | str | 12 |
| vessel name | str | 40 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| line count | int | 5 |

Owner: Underwriting team.
