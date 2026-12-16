# Emea2Transit Manifest

The nightly batch picks up open emea2transit manifest records and carries them into the bordereau extract.
Every change to a emea2transit manifest is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| transit ref | str | 16 |
| lien flag | bool | 1 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| created by | str | 12 |
| expiry date | date | 8 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Underwriting team.
