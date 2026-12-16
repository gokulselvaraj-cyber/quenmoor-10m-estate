# Baltic1Offshore Deductible

Every change to a baltic1offshore deductible is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the baltic1offshore deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| offshore ref | str | 12 |
| vessel name | str | 40 |
| expiry date | date | 8 |
| contact email | str | 80 |
| cargo class | code | 4 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |

Owner: Underwriting team.
