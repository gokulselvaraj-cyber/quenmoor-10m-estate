# Nordic Reinsurance Allocation

The nightly batch picks up open nordic reinsurance allocation records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic reinsurance allocation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| reinsurance ref | str | 12 |
| quantity | int | 9 |
| voyage ref | str | 16 |
| country code | code | 2 |
| created by | str | 12 |
| rate pct | dec | 7 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| remarks | str | 120 |

Owner: Operations team.
