# Emea Hull Clause

The nightly batch picks up open emea hull clause records and carries them into the bordereau extract.
Every change to a emea hull clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| hull ref | str | 10 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Underwriting team.
