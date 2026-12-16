# Baltic Reinsurance Certificate

The baltic reinsurance certificate is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic reinsurance certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| reinsurance ref | str | 12 |
| currency code | code | 3 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| created ts | ts | 26 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |

Owner: Underwriting team.
