# Levant Transit Cancellation

The nightly batch picks up open levant transit cancellation records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant transit cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| transit ref | str | 16 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| vessel name | str | 40 |
| priority | int | 3 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| expiry date | date | 8 |

Owner: Reinsurance team.
