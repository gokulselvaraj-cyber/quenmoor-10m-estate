# Gulf Reinsurance Document

Underwriting authority limits apply to the gulf reinsurance document; amounts above the limit go to a referral queue.
Every change to a gulf reinsurance document is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| reinsurance ref | str | 16 |
| broker ref | str | 14 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| container count | int | 5 |
| cargo class | code | 4 |
| net amount | dec | 15 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| deductible amount | dec | 15 |

Owner: Underwriting team.
