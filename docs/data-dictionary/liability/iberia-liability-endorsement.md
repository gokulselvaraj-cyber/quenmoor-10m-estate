# Iberia Liability Endorsement

The nightly batch picks up open iberia liability endorsement records and carries them into the bordereau extract.
Every change to a iberia liability endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| liability ref | str | 10 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |

Owner: Underwriting team.
