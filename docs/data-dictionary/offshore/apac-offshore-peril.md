# Apac Offshore Peril

Underwriting authority limits apply to the apac offshore peril; amounts above the limit go to a referral queue.
Finance reconciles the apac offshore peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| offshore ref | str | 12 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| insured name | str | 60 |
| broker ref | str | 14 |
| priority | int | 3 |
| port of discharge | str | 5 |
| country code | code | 2 |

Owner: Operations team.
