# Transit Cancellation

The nightly batch picks up open transit cancellation records and carries them into the bordereau extract.
Underwriting authority limits apply to the transit cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| transit ref | str | 10 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| created by | str | 12 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| container count | int | 5 |
| currency code | code | 3 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |

Owner: Operations team.
