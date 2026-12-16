# Gulf Cargo Journal

Underwriting authority limits apply to the gulf cargo journal; amounts above the limit go to a referral queue.
The gulf cargo journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| cargo ref | str | 10 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| contact email | str | 80 |
| line count | int | 5 |
| treaty ref | str | 12 |

Owner: Finance team.
