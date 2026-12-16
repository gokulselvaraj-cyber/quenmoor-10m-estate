# Baltic Fleet Voyage

Underwriting authority limits apply to the baltic fleet voyage; amounts above the limit go to a referral queue.
The baltic fleet voyage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| fleet ref | str | 12 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| container count | int | 5 |
| effective date | date | 8 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| status code | code | 3 |

Owner: Reinsurance team.
