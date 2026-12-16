# Levant Liability Ledger

The nightly batch picks up open levant liability ledger records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant liability ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| liability ref | str | 16 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| currency code | code | 3 |
| country code | code | 2 |
| effective date | date | 8 |
| status code | code | 3 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| vessel name | str | 40 |
| contact email | str | 80 |

Owner: Underwriting team.
