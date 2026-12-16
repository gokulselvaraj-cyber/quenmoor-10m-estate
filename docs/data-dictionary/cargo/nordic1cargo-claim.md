# Nordic1Cargo Claim

Underwriting authority limits apply to the nordic1cargo claim; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1cargo claim records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| cargo ref | str | 16 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| created ts | ts | 26 |

Owner: Reinsurance team.
