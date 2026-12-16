# Nordic1Broker Accumulation

The nordic1broker accumulation is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic1broker accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| broker ref | str | 12 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| created ts | ts | 26 |

Owner: Claims team.
