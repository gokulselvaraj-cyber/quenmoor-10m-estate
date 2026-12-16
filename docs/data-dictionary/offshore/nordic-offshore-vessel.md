# Nordic Offshore Vessel

Every change to a nordic offshore vessel is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic offshore vessel; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| offshore ref | str | 10 |
| broker ref | str | 14 |
| created by | str | 12 |
| vessel name | str | 40 |
| effective date | date | 8 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| cargo class | code | 4 |
| deductible amount | dec | 15 |
| remarks | str | 120 |

Owner: Reinsurance team.
