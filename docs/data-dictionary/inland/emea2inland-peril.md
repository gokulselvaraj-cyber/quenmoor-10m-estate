# Emea2Inland Peril

Underwriting authority limits apply to the emea2inland peril; amounts above the limit go to a referral queue.
Finance reconciles the emea2inland peril totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| inland ref | str | 16 |
| port of discharge | str | 5 |
| country code | code | 2 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| remarks | str | 120 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |

Owner: Claims team.
