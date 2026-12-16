# Emea1Offshore Surveyor

Every change to a emea1offshore surveyor is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1offshore surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| offshore ref | str | 10 |
| net amount | dec | 15 |
| container count | int | 5 |
| expiry date | date | 8 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| contact email | str | 80 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| insured name | str | 60 |
| broker ref | str | 14 |

Owner: Claims team.
