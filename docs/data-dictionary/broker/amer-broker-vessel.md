# Amer Broker Vessel

Finance reconciles the amer broker vessel totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer broker vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| broker ref | str | 12 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| peril code | code | 4 |
| vessel name | str | 40 |
| quantity | int | 9 |
| country code | code | 2 |
| expiry date | date | 8 |
| status code | code | 3 |
| lien flag | bool | 1 |

Owner: Operations team.
