# Levant2Broker Bordereau

The nightly batch picks up open levant2broker bordereau records and carries them into the bordereau extract.
The nightly batch picks up open levant2broker bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| broker ref | str | 16 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| status code | code | 3 |
| lien flag | bool | 1 |
| net amount | dec | 15 |
| quantity | int | 9 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| expiry date | date | 8 |

Owner: Claims team.
