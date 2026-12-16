# Emea1Project Insured

Every change to a emea1project insured is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the emea1project insured; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| project ref | str | 16 |
| tax amount | dec | 13 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| created by | str | 12 |
| expiry date | date | 8 |
| peril code | code | 4 |
| voyage ref | str | 16 |

Owner: Operations team.
