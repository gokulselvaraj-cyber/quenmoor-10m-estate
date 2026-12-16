# Nordic1Marine Certificate

Every change to a nordic1marine certificate is written to the audit table with the user id and a timestamp.
The nightly batch picks up open nordic1marine certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| marine ref | str | 10 |
| tax amount | dec | 13 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| country code | code | 2 |
| contact email | str | 80 |

Owner: Claims team.
