# Nordic1Broker Limit

Underwriting authority limits apply to the nordic1broker limit; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1broker limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| broker ref | str | 16 |
| voyage ref | str | 16 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| contact email | str | 80 |
| peril code | code | 4 |
| quantity | int | 9 |
| port of loading | str | 5 |
| country code | code | 2 |

Owner: Reinsurance team.
