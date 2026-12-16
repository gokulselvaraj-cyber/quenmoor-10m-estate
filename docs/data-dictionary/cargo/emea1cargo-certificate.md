# Emea1Cargo Certificate

Underwriting authority limits apply to the emea1cargo certificate; amounts above the limit go to a referral queue.
Every change to a emea1cargo certificate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| cargo ref | str | 16 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| status code | code | 3 |

Owner: Underwriting team.
