# Iberia1Inland Ledger

The nightly batch picks up open iberia1inland ledger records and carries them into the bordereau extract.
Underwriting authority limits apply to the iberia1inland ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| inland ref | str | 16 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| port of loading | str | 5 |
| tax amount | dec | 13 |
| currency code | code | 3 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| container count | int | 5 |
| deductible amount | dec | 15 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
