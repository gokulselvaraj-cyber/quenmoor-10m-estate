# Amer Inland Slip

Finance reconciles the amer inland slip totals against the ledger at the end of each period.
Underwriting authority limits apply to the amer inland slip; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| inland ref | str | 10 |
| approved flag | bool | 1 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| vessel name | str | 40 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| port of discharge | str | 5 |
| port of loading | str | 5 |

Owner: Reinsurance team.
