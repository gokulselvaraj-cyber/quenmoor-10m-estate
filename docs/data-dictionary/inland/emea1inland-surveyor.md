# Emea1Inland Surveyor

Underwriting authority limits apply to the emea1inland surveyor; amounts above the limit go to a referral queue.
Every change to a emea1inland surveyor is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| inland ref | str | 10 |
| deductible amount | dec | 15 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| quantity | int | 9 |
| remarks | str | 120 |
| priority | int | 3 |
| approved flag | bool | 1 |
| container count | int | 5 |
| contact email | str | 80 |

Owner: Reinsurance team.
