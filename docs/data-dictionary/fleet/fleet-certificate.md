# Fleet Certificate

Finance reconciles the fleet certificate totals against the ledger at the end of each period.
Underwriting authority limits apply to the fleet certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| fleet ref | str | 16 |
| country code | code | 2 |
| port of loading | str | 5 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| contact email | str | 80 |
| currency code | code | 3 |

Owner: Finance team.
