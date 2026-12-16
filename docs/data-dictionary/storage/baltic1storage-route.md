# Baltic1Storage Route

Every change to a baltic1storage route is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1storage route; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| route no | str | 12 |
| storage ref | str | 12 |
| cargo class | code | 4 |
| insured name | str | 60 |
| container count | int | 5 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |
| country code | code | 2 |
| port of loading | str | 5 |
| surveyor ref | str | 12 |

Owner: Operations team.
