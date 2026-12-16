# Emea Inland Manifest

The emea inland manifest is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea inland manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| inland ref | str | 10 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| created ts | ts | 26 |
| insured name | str | 60 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| broker ref | str | 14 |
| cargo class | code | 4 |

Owner: Operations team.
