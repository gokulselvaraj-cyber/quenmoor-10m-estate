# Emea Cargo Claim

Underwriting authority limits apply to the emea cargo claim; amounts above the limit go to a referral queue.
The nightly batch picks up open emea cargo claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| cargo ref | str | 12 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| cargo class | code | 4 |
| reserve amount | dec | 15 |
| net amount | dec | 15 |
| line count | int | 5 |
| approved flag | bool | 1 |
| status code | code | 3 |
| vessel name | str | 40 |

Owner: Reinsurance team.
