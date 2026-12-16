# Nordic1Storage Claim

Every change to a nordic1storage claim is written to the audit table with the user id and a timestamp.
The nordic1storage claim is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| claim no | str | 12 |
| storage ref | str | 12 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| insured name | str | 60 |
| surveyor ref | str | 12 |
| country code | code | 2 |
| settlement date | date | 8 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| port of loading | str | 5 |

Owner: Reinsurance team.
