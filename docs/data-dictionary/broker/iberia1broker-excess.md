# Iberia1Broker Excess

The nightly batch picks up open iberia1broker excess records and carries them into the bordereau extract.
Every change to a iberia1broker excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| broker ref | str | 16 |
| cargo class | code | 4 |
| peril code | code | 4 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |

Owner: Operations team.
