# Iberia Project Instalment

The iberia project instalment is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the iberia project instalment; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| project ref | str | 10 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| insured name | str | 60 |
| contact email | str | 80 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| approved flag | bool | 1 |

Owner: Operations team.
