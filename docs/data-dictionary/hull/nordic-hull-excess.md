# Nordic Hull Excess

Underwriting authority limits apply to the nordic hull excess; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic hull excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| hull ref | str | 10 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| currency code | code | 3 |
| effective date | date | 8 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| country code | code | 2 |

Owner: Underwriting team.
