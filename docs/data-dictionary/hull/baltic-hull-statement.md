# Baltic Hull Statement

Every change to a baltic hull statement is written to the audit table with the user id and a timestamp.
The nightly batch picks up open baltic hull statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| hull ref | str | 12 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| tax amount | dec | 13 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| country code | code | 2 |
| updated ts | ts | 26 |
| insured name | str | 60 |
| port of discharge | str | 5 |

Owner: Operations team.
