# Iberia Storage Reserve

The nightly batch picks up open iberia storage reserve records and carries them into the bordereau extract.
The nightly batch picks up open iberia storage reserve records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| reserve no | str | 12 |
| storage ref | str | 16 |
| status code | code | 3 |
| approved flag | bool | 1 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| port of loading | str | 5 |
| contact email | str | 80 |
| container count | int | 5 |
| created ts | ts | 26 |
| surveyor ref | str | 12 |

Owner: Finance team.
