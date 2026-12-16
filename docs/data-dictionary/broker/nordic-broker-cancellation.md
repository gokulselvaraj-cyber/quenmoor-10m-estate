# Nordic Broker Cancellation

Underwriting authority limits apply to the nordic broker cancellation; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic broker cancellation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| broker ref | str | 10 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| rate pct | dec | 7 |
| country code | code | 2 |
| currency code | code | 3 |
| contact email | str | 80 |

Owner: Claims team.
