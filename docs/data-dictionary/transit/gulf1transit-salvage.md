# Gulf1Transit Salvage

The gulf1transit salvage is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf1transit salvage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| transit ref | str | 16 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| created by | str | 12 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| status code | code | 3 |
| updated ts | ts | 26 |
| settlement date | date | 8 |

Owner: Underwriting team.
