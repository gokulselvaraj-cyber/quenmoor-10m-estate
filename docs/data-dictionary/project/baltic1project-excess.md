# Baltic1Project Excess

Every change to a baltic1project excess is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1project excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| project ref | str | 16 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| treaty ref | str | 12 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| country code | code | 2 |
| port of discharge | str | 5 |

Owner: Underwriting team.
