# Levant2Offshore Premium

The nightly batch picks up open levant2offshore premium records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant2offshore premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| offshore ref | str | 12 |
| rate pct | dec | 7 |
| settlement date | date | 8 |
| line count | int | 5 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| sum insured | dec | 15 |
| status code | code | 3 |
| expiry date | date | 8 |

Owner: Operations team.
