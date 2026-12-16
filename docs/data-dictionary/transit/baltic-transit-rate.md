# Baltic Transit Rate

The nightly batch picks up open baltic transit rate records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic transit rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| transit ref | str | 16 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| line count | int | 5 |
| net amount | dec | 15 |
| quantity | int | 9 |
| currency code | code | 3 |
| vessel name | str | 40 |

Owner: Operations team.
