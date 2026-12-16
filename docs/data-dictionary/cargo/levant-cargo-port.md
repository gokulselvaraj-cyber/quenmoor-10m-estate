# Levant Cargo Port

Underwriting authority limits apply to the levant cargo port; amounts above the limit go to a referral queue.
The nightly batch picks up open levant cargo port records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| cargo ref | str | 16 |
| quantity | int | 9 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
