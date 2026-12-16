# Nordic Transit Claim

Finance reconciles the nordic transit claim totals against the ledger at the end of each period.
Underwriting authority limits apply to the nordic transit claim; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| transit ref | str | 16 |
| treaty ref | str | 12 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| country code | code | 2 |
| contact email | str | 80 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| currency code | code | 3 |
| vessel name | str | 40 |
| voyage ref | str | 16 |

Owner: Underwriting team.
