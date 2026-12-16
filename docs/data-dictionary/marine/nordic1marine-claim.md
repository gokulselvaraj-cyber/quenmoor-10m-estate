# Nordic1Marine Claim

Underwriting authority limits apply to the nordic1marine claim; amounts above the limit go to a referral queue.
The nordic1marine claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| marine ref | str | 10 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| container count | int | 5 |
| peril code | code | 4 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| currency code | code | 3 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |

Owner: Operations team.
