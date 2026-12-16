# Emea2Storage Policy

Finance reconciles the emea2storage policy totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2storage policy; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| storage ref | str | 16 |
| status code | code | 3 |
| country code | code | 2 |
| port of loading | str | 5 |
| created by | str | 12 |
| rate pct | dec | 7 |
| insured name | str | 60 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| contact email | str | 80 |
| tax amount | dec | 13 |

Owner: Operations team.
