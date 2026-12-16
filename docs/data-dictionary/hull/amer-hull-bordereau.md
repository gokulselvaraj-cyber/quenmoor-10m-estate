# Amer Hull Bordereau

Underwriting authority limits apply to the amer hull bordereau; amounts above the limit go to a referral queue.
The nightly batch picks up open amer hull bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| hull ref | str | 12 |
| effective date | date | 8 |
| currency code | code | 3 |
| updated ts | ts | 26 |
| contact email | str | 80 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| insured name | str | 60 |
| port of loading | str | 5 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |

Owner: Operations team.
