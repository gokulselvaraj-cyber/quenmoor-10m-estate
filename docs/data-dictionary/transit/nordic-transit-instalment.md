# Nordic Transit Instalment

Underwriting authority limits apply to the nordic transit instalment; amounts above the limit go to a referral queue.
Every change to a nordic transit instalment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| instalment no | str | 12 |
| transit ref | str | 10 |
| treaty ref | str | 12 |
| port of discharge | str | 5 |
| deductible amount | dec | 15 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| priority | int | 3 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| port of loading | str | 5 |

Owner: Reinsurance team.
