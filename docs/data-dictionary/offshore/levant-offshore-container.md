# Levant Offshore Container

Underwriting authority limits apply to the levant offshore container; amounts above the limit go to a referral queue.
The nightly batch picks up open levant offshore container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| offshore ref | str | 16 |
| expiry date | date | 8 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| deductible amount | dec | 15 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| port of loading | str | 5 |

Owner: Operations team.
