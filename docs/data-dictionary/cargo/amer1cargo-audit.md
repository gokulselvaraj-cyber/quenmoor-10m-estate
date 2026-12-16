# Amer1Cargo Audit

The nightly batch picks up open amer1cargo audit records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1cargo audit; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| cargo ref | str | 12 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| approved flag | bool | 1 |
| insured name | str | 60 |
| created ts | ts | 26 |
| broker ref | str | 14 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| remarks | str | 120 |
| status code | code | 3 |

Owner: Finance team.
