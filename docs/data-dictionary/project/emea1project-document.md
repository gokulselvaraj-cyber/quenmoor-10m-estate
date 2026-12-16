# Emea1Project Document

Underwriting authority limits apply to the emea1project document; amounts above the limit go to a referral queue.
Every change to a emea1project document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| project ref | str | 10 |
| treaty ref | str | 12 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| effective date | date | 8 |
| net amount | dec | 15 |
| broker ref | str | 14 |
| remarks | str | 120 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
