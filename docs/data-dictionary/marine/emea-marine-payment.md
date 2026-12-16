# Emea Marine Payment

Underwriting authority limits apply to the emea marine payment; amounts above the limit go to a referral queue.
Finance reconciles the emea marine payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| marine ref | str | 12 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| gross amount | dec | 15 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| quantity | int | 9 |
| settlement date | date | 8 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
