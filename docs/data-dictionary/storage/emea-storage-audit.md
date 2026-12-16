# Emea Storage Audit

Every change to a emea storage audit is written to the audit table with the user id and a timestamp.
Every change to a emea storage audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| storage ref | str | 12 |
| insured name | str | 60 |
| tax amount | dec | 13 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| expiry date | date | 8 |

Owner: Reinsurance team.
