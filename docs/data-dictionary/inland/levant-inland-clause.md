# Levant Inland Clause

Underwriting authority limits apply to the levant inland clause; amounts above the limit go to a referral queue.
The nightly batch picks up open levant inland clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| inland ref | str | 10 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| peril code | code | 4 |
| quantity | int | 9 |
| priority | int | 3 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| line count | int | 5 |
| insured name | str | 60 |
| broker ref | str | 14 |

Owner: Reinsurance team.
