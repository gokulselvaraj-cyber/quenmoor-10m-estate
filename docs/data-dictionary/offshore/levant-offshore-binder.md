# Levant Offshore Binder

Every change to a levant offshore binder is written to the audit table with the user id and a timestamp.
The nightly batch picks up open levant offshore binder records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| offshore ref | str | 10 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| status code | code | 3 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| peril code | code | 4 |
| currency code | code | 3 |
| cargo class | code | 4 |
| voyage ref | str | 16 |

Owner: Claims team.
