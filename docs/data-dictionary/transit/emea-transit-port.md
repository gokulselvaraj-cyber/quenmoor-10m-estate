# Emea Transit Port

Underwriting authority limits apply to the emea transit port; amounts above the limit go to a referral queue.
The emea transit port is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| transit ref | str | 12 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| surveyor ref | str | 12 |
| updated ts | ts | 26 |
| country code | code | 2 |
| broker ref | str | 14 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |

Owner: Operations team.
