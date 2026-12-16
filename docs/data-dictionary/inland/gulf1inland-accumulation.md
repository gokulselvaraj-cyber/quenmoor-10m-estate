# Gulf1Inland Accumulation

Underwriting authority limits apply to the gulf1inland accumulation; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1inland accumulation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| inland ref | str | 16 |
| broker ref | str | 14 |
| port of discharge | str | 5 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| status code | code | 3 |
| currency code | code | 3 |
| vessel name | str | 40 |
| contact email | str | 80 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
