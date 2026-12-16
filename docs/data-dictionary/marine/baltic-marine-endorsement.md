# Baltic Marine Endorsement

Underwriting authority limits apply to the baltic marine endorsement; amounts above the limit go to a referral queue.
The baltic marine endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| marine ref | str | 10 |
| remarks | str | 120 |
| expiry date | date | 8 |
| created by | str | 12 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |
| status code | code | 3 |
| rate pct | dec | 7 |
| cargo class | code | 4 |

Owner: Finance team.
