# Baltic Offshore Premium

The nightly batch picks up open baltic offshore premium records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic offshore premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| offshore ref | str | 10 |
| priority | int | 3 |
| currency code | code | 3 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| tax amount | dec | 13 |
| line count | int | 5 |
| quantity | int | 9 |
| port of loading | str | 5 |
| status code | code | 3 |

Owner: Reinsurance team.
