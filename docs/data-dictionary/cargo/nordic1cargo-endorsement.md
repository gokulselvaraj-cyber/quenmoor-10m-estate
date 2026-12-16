# Nordic1Cargo Endorsement

The nordic1cargo endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a nordic1cargo endorsement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| cargo ref | str | 16 |
| tax amount | dec | 13 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| lien flag | bool | 1 |
| insured name | str | 60 |
| port of loading | str | 5 |
| peril code | code | 4 |

Owner: Reinsurance team.
