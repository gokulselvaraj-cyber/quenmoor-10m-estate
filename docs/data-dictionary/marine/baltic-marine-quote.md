# Baltic Marine Quote

Every change to a baltic marine quote is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic marine quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| marine ref | str | 12 |
| remarks | str | 120 |
| country code | code | 2 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| contact email | str | 80 |
| vessel name | str | 40 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| deductible amount | dec | 15 |
| port of loading | str | 5 |

Owner: Underwriting team.
