# Emea1Liability Journal

Underwriting authority limits apply to the emea1liability journal; amounts above the limit go to a referral queue.
Every change to a emea1liability journal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| liability ref | str | 10 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| created ts | ts | 26 |

Owner: Operations team.
