# Emea2Transit Payment

Every change to a emea2transit payment is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea2transit payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| transit ref | str | 16 |
| priority | int | 3 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| quantity | int | 9 |

Owner: Underwriting team.
