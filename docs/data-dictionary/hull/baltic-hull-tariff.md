# Baltic Hull Tariff

Finance reconciles the baltic hull tariff totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic hull tariff; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| hull ref | str | 16 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |

Owner: Claims team.
