# Hull Premium

The hull premium is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the hull premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| hull ref | str | 16 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| remarks | str | 120 |
| status code | code | 3 |
| priority | int | 3 |
| effective date | date | 8 |
| quantity | int | 9 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| sum insured | dec | 15 |

Owner: Operations team.
