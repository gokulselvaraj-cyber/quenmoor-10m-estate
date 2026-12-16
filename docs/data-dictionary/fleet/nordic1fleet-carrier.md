# Nordic1Fleet Carrier

The nordic1fleet carrier is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic1fleet carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| fleet ref | str | 10 |
| container count | int | 5 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| priority | int | 3 |
| cargo class | code | 4 |

Owner: Operations team.
