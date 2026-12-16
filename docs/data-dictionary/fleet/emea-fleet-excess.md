# Emea Fleet Excess

Every change to a emea fleet excess is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea fleet excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| fleet ref | str | 16 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| country code | code | 2 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |

Owner: Finance team.
