# Gulf1Marine Audit

Every change to a gulf1marine audit is written to the audit table with the user id and a timestamp.
The gulf1marine audit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| marine ref | str | 10 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Operations team.
