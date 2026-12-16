# Apac Inland Invoice

Underwriting authority limits apply to the apac inland invoice; amounts above the limit go to a referral queue.
The nightly batch picks up open apac inland invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| inland ref | str | 10 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| cargo class | code | 4 |
| treaty ref | str | 12 |
| container count | int | 5 |
| priority | int | 3 |
| voyage ref | str | 16 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| created ts | ts | 26 |

Owner: Claims team.
