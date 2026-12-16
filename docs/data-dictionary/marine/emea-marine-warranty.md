# Emea Marine Warranty

Underwriting authority limits apply to the emea marine warranty; amounts above the limit go to a referral queue.
The nightly batch picks up open emea marine warranty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| marine ref | str | 12 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| quantity | int | 9 |
| insured name | str | 60 |
| currency code | code | 3 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| status code | code | 3 |
| container count | int | 5 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
