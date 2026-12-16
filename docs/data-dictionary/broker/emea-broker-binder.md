# Emea Broker Binder

Underwriting authority limits apply to the emea broker binder; amounts above the limit go to a referral queue.
Every change to a emea broker binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| broker ref | str | 10 |
| net amount | dec | 15 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |
| sum insured | dec | 15 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| updated ts | ts | 26 |
| vessel name | str | 40 |

Owner: Underwriting team.
