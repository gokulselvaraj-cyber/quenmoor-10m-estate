# Amer1Hull Recovery

Underwriting authority limits apply to the amer1hull recovery; amounts above the limit go to a referral queue.
Finance reconciles the amer1hull recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| hull ref | str | 10 |
| insured name | str | 60 |
| peril code | code | 4 |
| status code | code | 3 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| currency code | code | 3 |
| expiry date | date | 8 |
| quantity | int | 9 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
