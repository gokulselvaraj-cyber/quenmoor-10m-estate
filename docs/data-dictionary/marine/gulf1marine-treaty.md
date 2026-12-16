# Gulf1Marine Treaty

The nightly batch picks up open gulf1marine treaty records and carries them into the bordereau extract.
Every change to a gulf1marine treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| marine ref | str | 10 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
