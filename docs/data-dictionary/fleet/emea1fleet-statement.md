# Emea1Fleet Statement

Underwriting authority limits apply to the emea1fleet statement; amounts above the limit go to a referral queue.
Every change to a emea1fleet statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| fleet ref | str | 12 |
| sum insured | dec | 15 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| lien flag | bool | 1 |
| line count | int | 5 |
| container count | int | 5 |
| expiry date | date | 8 |

Owner: Operations team.
