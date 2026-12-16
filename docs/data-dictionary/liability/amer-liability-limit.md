# Amer Liability Limit

The nightly batch picks up open amer liability limit records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer liability limit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| liability ref | str | 12 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| status code | code | 3 |
| expiry date | date | 8 |
| country code | code | 2 |
| line count | int | 5 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| rate pct | dec | 7 |
| port of loading | str | 5 |

Owner: Operations team.
