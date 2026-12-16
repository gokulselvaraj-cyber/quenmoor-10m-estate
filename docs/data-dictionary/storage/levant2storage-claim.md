# Levant2Storage Claim

Every change to a levant2storage claim is written to the audit table with the user id and a timestamp.
The levant2storage claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| storage ref | str | 12 |
| deductible amount | dec | 15 |
| status code | code | 3 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| cargo class | code | 4 |
| insured name | str | 60 |
| sum insured | dec | 15 |
| broker ref | str | 14 |

Owner: Operations team.
