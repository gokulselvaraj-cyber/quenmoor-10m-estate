# Levant2Reinsurance Allocation

Underwriting authority limits apply to the levant2reinsurance allocation; amounts above the limit go to a referral queue.
Every change to a levant2reinsurance allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| reinsurance ref | str | 12 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |
| rate pct | dec | 7 |
| approved flag | bool | 1 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| lien flag | bool | 1 |

Owner: Underwriting team.
