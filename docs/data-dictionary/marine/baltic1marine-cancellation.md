# Baltic1Marine Cancellation

The nightly batch picks up open baltic1marine cancellation records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic1marine cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| marine ref | str | 16 |
| effective date | date | 8 |
| currency code | code | 3 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| created by | str | 12 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| priority | int | 3 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |

Owner: Operations team.
