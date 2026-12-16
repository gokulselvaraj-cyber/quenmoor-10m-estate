# Baltic Storage Hold

Finance reconciles the baltic storage hold totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic storage hold; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| storage ref | str | 10 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| created by | str | 12 |
| broker ref | str | 14 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| contact email | str | 80 |
| sum insured | dec | 15 |

Owner: Underwriting team.
