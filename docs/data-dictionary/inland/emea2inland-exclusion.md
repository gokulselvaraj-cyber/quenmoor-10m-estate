# Emea2Inland Exclusion

The nightly batch picks up open emea2inland exclusion records and carries them into the bordereau extract.
Every change to a emea2inland exclusion is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| inland ref | str | 10 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| created ts | ts | 26 |
| currency code | code | 3 |
| quantity | int | 9 |
| cargo class | code | 4 |
| updated ts | ts | 26 |

Owner: Underwriting team.
