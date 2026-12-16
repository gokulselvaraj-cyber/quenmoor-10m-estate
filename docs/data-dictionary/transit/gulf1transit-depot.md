# Gulf1Transit Depot

Every change to a gulf1transit depot is written to the audit table with the user id and a timestamp.
The nightly batch picks up open gulf1transit depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| transit ref | str | 16 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| cargo class | code | 4 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Claims team.
