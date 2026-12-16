# Amer Hull Settlement

Underwriting authority limits apply to the amer hull settlement; amounts above the limit go to a referral queue.
The nightly batch picks up open amer hull settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| hull ref | str | 10 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |
| priority | int | 3 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| tax amount | dec | 13 |

Owner: Claims team.
