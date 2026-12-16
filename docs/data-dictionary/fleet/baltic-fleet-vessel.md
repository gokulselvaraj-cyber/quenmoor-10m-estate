# Baltic Fleet Vessel

Underwriting authority limits apply to the baltic fleet vessel; amounts above the limit go to a referral queue.
The baltic fleet vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| fleet ref | str | 12 |
| vessel name | str | 40 |
| created by | str | 12 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| priority | int | 3 |

Owner: Finance team.
