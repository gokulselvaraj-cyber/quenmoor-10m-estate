# Gulf Storage Port

The nightly batch picks up open gulf storage port records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf storage port; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| port no | str | 12 |
| storage ref | str | 16 |
| created ts | ts | 26 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| created by | str | 12 |
| effective date | date | 8 |
| currency code | code | 3 |
| expiry date | date | 8 |
| cancelled flag | bool | 1 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |

Owner: Claims team.
