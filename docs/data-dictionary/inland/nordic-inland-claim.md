# Nordic Inland Claim

The nordic inland claim is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic inland claim; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| inland ref | str | 10 |
| priority | int | 3 |
| quantity | int | 9 |
| container count | int | 5 |
| insured name | str | 60 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| country code | code | 2 |
| approved flag | bool | 1 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |

Owner: Underwriting team.
