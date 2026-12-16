# Amer1Offshore Carrier

Underwriting authority limits apply to the amer1offshore carrier; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1offshore carrier records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| offshore ref | str | 12 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| contact email | str | 80 |
| remarks | str | 120 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| expiry date | date | 8 |

Owner: Finance team.
