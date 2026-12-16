# Baltic1Hull Statement

Every change to a baltic1hull statement is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic1hull statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| hull ref | str | 10 |
| tax amount | dec | 13 |
| vessel name | str | 40 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| cargo class | code | 4 |
| priority | int | 3 |
| effective date | date | 8 |
| container count | int | 5 |
| reserve amount | dec | 15 |
| contact email | str | 80 |
| peril code | code | 4 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
