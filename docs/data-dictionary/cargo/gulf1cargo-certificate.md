# Gulf1Cargo Certificate

Every change to a gulf1cargo certificate is written to the audit table with the user id and a timestamp.
The gulf1cargo certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| cargo ref | str | 16 |
| treaty ref | str | 12 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| peril code | code | 4 |
| vessel name | str | 40 |

Owner: Reinsurance team.
