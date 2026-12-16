# Apac Marine Invoice

The nightly batch picks up open apac marine invoice records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac marine invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| marine ref | str | 16 |
| contact email | str | 80 |
| created ts | ts | 26 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| line count | int | 5 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| currency code | code | 3 |
| created by | str | 12 |

Owner: Claims team.
