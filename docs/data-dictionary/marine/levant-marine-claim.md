# Levant Marine Claim

The nightly batch picks up open levant marine claim records and carries them into the bordereau extract.
Underwriting authority limits apply to the levant marine claim; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| marine ref | str | 16 |
| lien flag | bool | 1 |
| status code | code | 3 |
| cargo class | code | 4 |
| peril code | code | 4 |
| sum insured | dec | 15 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| gross weight kg | dec | 11 |
| priority | int | 3 |

Owner: Underwriting team.
