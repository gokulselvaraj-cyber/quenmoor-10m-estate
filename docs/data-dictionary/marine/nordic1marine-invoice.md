# Nordic1Marine Invoice

Underwriting authority limits apply to the nordic1marine invoice; amounts above the limit go to a referral queue.
Every change to a nordic1marine invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| marine ref | str | 16 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| peril code | code | 4 |
| priority | int | 3 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |

Owner: Reinsurance team.
