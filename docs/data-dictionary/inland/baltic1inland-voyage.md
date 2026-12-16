# Baltic1Inland Voyage

Underwriting authority limits apply to the baltic1inland voyage; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic1inland voyage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| inland ref | str | 10 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| expiry date | date | 8 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| status code | code | 3 |

Owner: Underwriting team.
