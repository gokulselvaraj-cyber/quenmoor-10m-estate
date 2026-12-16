# Fleet Exposure

Every change to a fleet exposure is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the fleet exposure; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| fleet ref | str | 10 |
| effective date | date | 8 |
| settlement date | date | 8 |
| insured name | str | 60 |
| created ts | ts | 26 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| expiry date | date | 8 |

Owner: Reinsurance team.
