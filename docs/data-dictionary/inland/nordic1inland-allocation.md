# Nordic1Inland Allocation

The nightly batch picks up open nordic1inland allocation records and carries them into the bordereau extract.
Every change to a nordic1inland allocation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| inland ref | str | 16 |
| country code | code | 2 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| vessel name | str | 40 |
| priority | int | 3 |

Owner: Underwriting team.
