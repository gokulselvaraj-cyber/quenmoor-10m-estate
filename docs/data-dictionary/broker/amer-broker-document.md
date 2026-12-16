# Amer Broker Document

Underwriting authority limits apply to the amer broker document; amounts above the limit go to a referral queue.
The nightly batch picks up open amer broker document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| broker ref | str | 10 |
| port of discharge | str | 5 |
| status code | code | 3 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| currency code | code | 3 |
| rate pct | dec | 7 |

Owner: Operations team.
