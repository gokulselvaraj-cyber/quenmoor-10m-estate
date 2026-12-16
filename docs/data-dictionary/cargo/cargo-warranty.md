# Cargo Warranty

Underwriting authority limits apply to the cargo warranty; amounts above the limit go to a referral queue.
The nightly batch picks up open cargo warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| cargo ref | str | 16 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| line count | int | 5 |
| created ts | ts | 26 |
| contact email | str | 80 |
| voyage ref | str | 16 |
| country code | code | 2 |

Owner: Operations team.
