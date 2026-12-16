# Apac Project Warranty

The nightly batch picks up open apac project warranty records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac project warranty; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| project ref | str | 16 |
| created ts | ts | 26 |
| line count | int | 5 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| currency code | code | 3 |

Owner: Operations team.
