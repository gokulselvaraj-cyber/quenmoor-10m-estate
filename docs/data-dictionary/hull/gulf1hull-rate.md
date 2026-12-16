# Gulf1Hull Rate

Underwriting authority limits apply to the gulf1hull rate; amounts above the limit go to a referral queue.
The gulf1hull rate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| hull ref | str | 16 |
| broker ref | str | 14 |
| country code | code | 2 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| container count | int | 5 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |

Owner: Claims team.
