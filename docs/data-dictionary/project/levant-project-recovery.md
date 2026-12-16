# Levant Project Recovery

The levant project recovery is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open levant project recovery records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| project ref | str | 12 |
| tax amount | dec | 13 |
| created ts | ts | 26 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| port of loading | str | 5 |

Owner: Claims team.
