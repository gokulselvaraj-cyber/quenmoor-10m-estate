# Baltic1Liability Tariff

Underwriting authority limits apply to the baltic1liability tariff; amounts above the limit go to a referral queue.
Every change to a baltic1liability tariff is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| liability ref | str | 16 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| container count | int | 5 |

Owner: Operations team.
