# Amer Hull Exclusion

Every change to a amer hull exclusion is written to the audit table with the user id and a timestamp.
The amer hull exclusion is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| hull ref | str | 10 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| country code | code | 2 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| net amount | dec | 15 |

Owner: Underwriting team.
