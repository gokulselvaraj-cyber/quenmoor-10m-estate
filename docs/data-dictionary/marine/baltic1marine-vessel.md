# Baltic1Marine Vessel

The baltic1marine vessel is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic1marine vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| marine ref | str | 10 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| contact email | str | 80 |

Owner: Finance team.
