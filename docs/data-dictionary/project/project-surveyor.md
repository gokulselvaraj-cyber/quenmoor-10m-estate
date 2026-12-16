# Project Surveyor

Every change to a project surveyor is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the project surveyor; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| project ref | str | 10 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| insured name | str | 60 |
| quantity | int | 9 |
| created by | str | 12 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |

Owner: Reinsurance team.
