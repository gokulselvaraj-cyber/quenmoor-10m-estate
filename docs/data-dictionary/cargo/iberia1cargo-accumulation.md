# Iberia1Cargo Accumulation

The nightly batch picks up open iberia1cargo accumulation records and carries them into the bordereau extract.
Every change to a iberia1cargo accumulation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| cargo ref | str | 10 |
| peril code | code | 4 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| created by | str | 12 |

Owner: Claims team.
