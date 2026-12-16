# Amer1Transit Audit

Underwriting authority limits apply to the amer1transit audit; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1transit audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| transit ref | str | 16 |
| insured name | str | 60 |
| status code | code | 3 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| expiry date | date | 8 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| quantity | int | 9 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
