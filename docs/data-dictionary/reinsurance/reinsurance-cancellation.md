# Reinsurance Cancellation

Underwriting authority limits apply to the reinsurance cancellation; amounts above the limit go to a referral queue.
Every change to a reinsurance cancellation is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| reinsurance ref | str | 16 |
| created by | str | 12 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| status code | code | 3 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| currency code | code | 3 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
