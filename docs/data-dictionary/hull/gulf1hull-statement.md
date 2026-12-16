# Gulf1Hull Statement

The gulf1hull statement is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open gulf1hull statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| hull ref | str | 16 |
| line count | int | 5 |
| updated ts | ts | 26 |
| priority | int | 3 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| broker ref | str | 14 |
| container count | int | 5 |
| vessel name | str | 40 |
| lien flag | bool | 1 |

Owner: Claims team.
