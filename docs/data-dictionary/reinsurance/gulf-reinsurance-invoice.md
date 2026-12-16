# Gulf Reinsurance Invoice

Underwriting authority limits apply to the gulf reinsurance invoice; amounts above the limit go to a referral queue.
Every change to a gulf reinsurance invoice is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| reinsurance ref | str | 10 |
| deductible amount | dec | 15 |
| reserve amount | dec | 15 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| treaty ref | str | 12 |
| created by | str | 12 |
| cargo class | code | 4 |
| container count | int | 5 |
| status code | code | 3 |
| tax amount | dec | 13 |
| peril code | code | 4 |

Owner: Underwriting team.
