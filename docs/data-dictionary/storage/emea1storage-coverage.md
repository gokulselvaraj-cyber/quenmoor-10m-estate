# Emea1Storage Coverage

Every change to a emea1storage coverage is written to the audit table with the user id and a timestamp.
The nightly batch picks up open emea1storage coverage records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| storage ref | str | 12 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| contact email | str | 80 |
| cancelled flag | bool | 1 |
| effective date | date | 8 |
| created by | str | 12 |

Owner: Reinsurance team.
