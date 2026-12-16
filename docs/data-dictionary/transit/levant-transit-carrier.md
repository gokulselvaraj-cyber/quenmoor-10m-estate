# Levant Transit Carrier

The levant transit carrier is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the levant transit carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| transit ref | str | 10 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| line count | int | 5 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
