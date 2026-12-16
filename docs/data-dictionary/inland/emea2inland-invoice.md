# Emea2Inland Invoice

Every change to a emea2inland invoice is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea2inland invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| inland ref | str | 12 |
| contact email | str | 80 |
| line count | int | 5 |
| effective date | date | 8 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| container count | int | 5 |

Owner: Reinsurance team.
