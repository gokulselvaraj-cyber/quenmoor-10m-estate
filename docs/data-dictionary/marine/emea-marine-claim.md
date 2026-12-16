# Emea Marine Claim

Every change to a emea marine claim is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea marine claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| marine ref | str | 10 |
| expiry date | date | 8 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |

Owner: Operations team.
