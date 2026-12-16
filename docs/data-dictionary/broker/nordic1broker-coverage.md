# Nordic1Broker Coverage

Underwriting authority limits apply to the nordic1broker coverage; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1broker coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| broker ref | str | 10 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| priority | int | 3 |
| status code | code | 3 |
| voyage ref | str | 16 |
| port of discharge | str | 5 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |

Owner: Underwriting team.
