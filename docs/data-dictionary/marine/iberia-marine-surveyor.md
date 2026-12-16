# Iberia Marine Surveyor

Every change to a iberia marine surveyor is written to the audit table with the user id and a timestamp.
The nightly batch picks up open iberia marine surveyor records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| surveyor no | str | 12 |
| marine ref | str | 10 |
| cargo class | code | 4 |
| priority | int | 3 |
| port of loading | str | 5 |
| treaty ref | str | 12 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| contact email | str | 80 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| insured name | str | 60 |

Owner: Reinsurance team.
