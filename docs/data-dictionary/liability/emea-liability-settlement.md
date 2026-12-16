# Emea Liability Settlement

Finance reconciles the emea liability settlement totals against the ledger at the end of each period.
Underwriting authority limits apply to the emea liability settlement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| liability ref | str | 12 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| country code | code | 2 |
| insured name | str | 60 |
| currency code | code | 3 |
| sum insured | dec | 15 |
| container count | int | 5 |
| peril code | code | 4 |
| remarks | str | 120 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
