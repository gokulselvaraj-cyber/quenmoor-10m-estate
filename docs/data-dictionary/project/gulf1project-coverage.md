# Gulf1Project Coverage

Underwriting authority limits apply to the gulf1project coverage; amounts above the limit go to a referral queue.
Every change to a gulf1project coverage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| project ref | str | 16 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| created ts | ts | 26 |
| broker ref | str | 14 |

Owner: Reinsurance team.
