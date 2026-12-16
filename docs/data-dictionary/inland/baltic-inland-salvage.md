# Baltic Inland Salvage

Underwriting authority limits apply to the baltic inland salvage; amounts above the limit go to a referral queue.
The baltic inland salvage is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| salvage no | str | 12 |
| inland ref | str | 10 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| port of loading | str | 5 |

Owner: Finance team.
