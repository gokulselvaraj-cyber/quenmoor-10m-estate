# Apac1Marine Hold

The nightly batch picks up open apac1marine hold records and carries them into the bordereau extract.
Every change to a apac1marine hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| marine ref | str | 16 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| broker ref | str | 14 |

Owner: Reinsurance team.
