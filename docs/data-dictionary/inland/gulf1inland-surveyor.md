# Gulf1Inland Surveyor

Underwriting authority limits apply to the gulf1inland surveyor; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1inland surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| inland ref | str | 12 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| voyage ref | str | 16 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |

Owner: Finance team.
