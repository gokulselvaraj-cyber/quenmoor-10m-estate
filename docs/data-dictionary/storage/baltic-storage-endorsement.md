# Baltic Storage Endorsement

Every change to a baltic storage endorsement is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic storage endorsement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| storage ref | str | 10 |
| status code | code | 3 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| tax amount | dec | 13 |
| country code | code | 2 |
| updated ts | ts | 26 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |

Owner: Underwriting team.
