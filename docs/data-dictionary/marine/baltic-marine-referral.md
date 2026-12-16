# Baltic Marine Referral

Every change to a baltic marine referral is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic marine referral totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| marine ref | str | 10 |
| expiry date | date | 8 |
| treaty ref | str | 12 |
| effective date | date | 8 |
| quantity | int | 9 |
| status code | code | 3 |
| line count | int | 5 |
| contact email | str | 80 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| currency code | code | 3 |

Owner: Reinsurance team.
