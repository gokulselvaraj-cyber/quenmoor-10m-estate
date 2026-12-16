# Apac1Hull Certificate

Every change to a apac1hull certificate is written to the audit table with the user id and a timestamp.
The apac1hull certificate is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| hull ref | str | 16 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| lien flag | bool | 1 |

Owner: Underwriting team.
