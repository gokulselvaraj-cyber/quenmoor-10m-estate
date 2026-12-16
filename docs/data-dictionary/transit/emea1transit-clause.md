# Emea1Transit Clause

The nightly batch picks up open emea1transit clause records and carries them into the bordereau extract.
Every change to a emea1transit clause is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| transit ref | str | 12 |
| created by | str | 12 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| line count | int | 5 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| status code | code | 3 |

Owner: Claims team.
