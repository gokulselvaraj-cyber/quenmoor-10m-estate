# Levant2Marine Manifest

Underwriting authority limits apply to the levant2marine manifest; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2marine manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| marine ref | str | 16 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| country code | code | 2 |
| reserve amount | dec | 15 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |

Owner: Underwriting team.
