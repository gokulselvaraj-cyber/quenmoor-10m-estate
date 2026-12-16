# Nordic1Cargo Commission

Every change to a nordic1cargo commission is written to the audit table with the user id and a timestamp.
Every change to a nordic1cargo commission is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| cargo ref | str | 12 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| cargo class | code | 4 |
| expiry date | date | 8 |

Owner: Underwriting team.
