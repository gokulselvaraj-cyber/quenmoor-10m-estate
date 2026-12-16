# Emea1Marine Certificate

Underwriting authority limits apply to the emea1marine certificate; amounts above the limit go to a referral queue.
The emea1marine certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| marine ref | str | 12 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| country code | code | 2 |
| port of discharge | str | 5 |
| priority | int | 3 |
| gross amount | dec | 15 |
| container count | int | 5 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| created ts | ts | 26 |

Owner: Reinsurance team.
