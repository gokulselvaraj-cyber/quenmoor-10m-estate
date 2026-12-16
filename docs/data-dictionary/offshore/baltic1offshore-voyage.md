# Baltic1Offshore Voyage

The nightly batch picks up open baltic1offshore voyage records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic1offshore voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| offshore ref | str | 16 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| status code | code | 3 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| priority | int | 3 |
| insured name | str | 60 |

Owner: Underwriting team.
