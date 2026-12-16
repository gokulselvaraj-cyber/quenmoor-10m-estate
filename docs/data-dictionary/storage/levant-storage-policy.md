# Levant Storage Policy

Underwriting authority limits apply to the levant storage policy; amounts above the limit go to a referral queue.
Finance reconciles the levant storage policy totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| storage ref | str | 10 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| contact email | str | 80 |
| priority | int | 3 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| currency code | code | 3 |
| lien flag | bool | 1 |

Owner: Operations team.
