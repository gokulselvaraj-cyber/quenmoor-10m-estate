# Apac1Hull Allocation

Every change to a apac1hull allocation is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1hull allocation records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| allocation no | str | 12 |
| hull ref | str | 16 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |

Owner: Claims team.
