# Amer Broker Excess

The nightly batch picks up open amer broker excess records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer broker excess; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| broker ref | str | 10 |
| gross amount | dec | 15 |
| line count | int | 5 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| country code | code | 2 |
| created ts | ts | 26 |

Owner: Operations team.
