# Nordic Transit Hold

The nordic transit hold is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic transit hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| transit ref | str | 12 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| country code | code | 2 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| contact email | str | 80 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| settlement date | date | 8 |

Owner: Finance team.
