# Amer Offshore Certificate

The amer offshore certificate is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open amer offshore certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| offshore ref | str | 10 |
| currency code | code | 3 |
| container count | int | 5 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| voyage ref | str | 16 |
| country code | code | 2 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |

Owner: Underwriting team.
