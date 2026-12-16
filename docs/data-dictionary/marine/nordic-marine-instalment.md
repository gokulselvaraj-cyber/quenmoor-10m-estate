# Nordic Marine Instalment

The nightly batch picks up open nordic marine instalment records and carries them into the bordereau extract.
Every change to a nordic marine instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| marine ref | str | 12 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| vessel name | str | 40 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| created by | str | 12 |
| treaty ref | str | 12 |
| priority | int | 3 |
| gross weight kg | dec | 11 |

Owner: Reinsurance team.
