# Nordic1Broker Warranty

The nightly batch picks up open nordic1broker warranty records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic1broker warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| broker ref | str | 16 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| line count | int | 5 |
| insured name | str | 60 |
| contact email | str | 80 |

Owner: Underwriting team.
