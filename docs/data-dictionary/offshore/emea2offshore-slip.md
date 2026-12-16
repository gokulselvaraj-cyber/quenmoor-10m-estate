# Emea2Offshore Slip

The emea2offshore slip is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea2offshore slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| offshore ref | str | 16 |
| net amount | dec | 15 |
| insured name | str | 60 |
| quantity | int | 9 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| created ts | ts | 26 |

Owner: Claims team.
