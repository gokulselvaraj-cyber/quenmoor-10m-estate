# Amer Cargo Carrier

The nightly batch picks up open amer cargo carrier records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer cargo carrier; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| cargo ref | str | 16 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| insured name | str | 60 |
| contact email | str | 80 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
