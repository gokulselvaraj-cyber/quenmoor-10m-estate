# Storage Audit

The storage audit is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a storage audit is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| storage ref | str | 16 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| created by | str | 12 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| reserve amount | dec | 15 |

Owner: Underwriting team.
