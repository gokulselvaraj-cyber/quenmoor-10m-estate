# Emea Broker Audit

Underwriting authority limits apply to the emea broker audit; amounts above the limit go to a referral queue.
Every change to a emea broker audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| broker ref | str | 12 |
| lien flag | bool | 1 |
| container count | int | 5 |
| status code | code | 3 |
| sum insured | dec | 15 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| priority | int | 3 |
| created ts | ts | 26 |
| port of discharge | str | 5 |
| line count | int | 5 |

Owner: Underwriting team.
