# Amer1Cargo Depot

The nightly batch picks up open amer1cargo depot records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1cargo depot; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| cargo ref | str | 12 |
| remarks | str | 120 |
| expiry date | date | 8 |
| status code | code | 3 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| port of loading | str | 5 |
| broker ref | str | 14 |
| deductible amount | dec | 15 |

Owner: Operations team.
