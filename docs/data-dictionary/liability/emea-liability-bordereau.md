# Emea Liability Bordereau

The emea liability bordereau is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea liability bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| liability ref | str | 16 |
| status code | code | 3 |
| port of discharge | str | 5 |
| priority | int | 3 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| surveyor ref | str | 12 |

Owner: Claims team.
