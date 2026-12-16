# Emea2Storage Exposure

Finance reconciles the emea2storage exposure totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea2storage exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| storage ref | str | 10 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| status code | code | 3 |
| currency code | code | 3 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| settlement date | date | 8 |
| effective date | date | 8 |
| remarks | str | 120 |
| insured name | str | 60 |

Owner: Underwriting team.
