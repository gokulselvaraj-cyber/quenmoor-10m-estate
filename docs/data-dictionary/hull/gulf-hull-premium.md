# Gulf Hull Premium

Every change to a gulf hull premium is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf hull premium; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| hull ref | str | 12 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| container count | int | 5 |
| quantity | int | 9 |
| broker ref | str | 14 |
| priority | int | 3 |
| contact email | str | 80 |
| created by | str | 12 |
| cargo class | code | 4 |

Owner: Operations team.
