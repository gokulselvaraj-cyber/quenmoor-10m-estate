# Apac1Project Renewal

Every change to a apac1project renewal is written to the audit table with the user id and a timestamp.
The nightly batch picks up open apac1project renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| project ref | str | 12 |
| lien flag | bool | 1 |
| line count | int | 5 |
| effective date | date | 8 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| contact email | str | 80 |
| expiry date | date | 8 |
| reserve amount | dec | 15 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |

Owner: Finance team.
