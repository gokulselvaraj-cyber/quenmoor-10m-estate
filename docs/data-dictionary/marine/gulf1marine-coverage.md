# Gulf1Marine Coverage

The nightly batch picks up open gulf1marine coverage records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1marine coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| marine ref | str | 16 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| status code | code | 3 |
| broker ref | str | 14 |
| currency code | code | 3 |
| peril code | code | 4 |
| treaty ref | str | 12 |
| effective date | date | 8 |

Owner: Operations team.
