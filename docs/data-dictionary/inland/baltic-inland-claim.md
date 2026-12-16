# Baltic Inland Claim

The baltic inland claim is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the baltic inland claim; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| inland ref | str | 10 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Operations team.
