# Nordic1Broker Payment

Underwriting authority limits apply to the nordic1broker payment; amounts above the limit go to a referral queue.
Every change to a nordic1broker payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| broker ref | str | 12 |
| gross amount | dec | 15 |
| country code | code | 2 |
| status code | code | 3 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| voyage ref | str | 16 |
| priority | int | 3 |

Owner: Reinsurance team.
