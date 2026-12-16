# Emea1Storage Hold

Underwriting authority limits apply to the emea1storage hold; amounts above the limit go to a referral queue.
Finance reconciles the emea1storage hold totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| storage ref | str | 12 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| approved flag | bool | 1 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| currency code | code | 3 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Claims team.
