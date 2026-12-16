# Iberia Broker Quote

The nightly batch picks up open iberia broker quote records and carries them into the bordereau extract.
The nightly batch picks up open iberia broker quote records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| quote no | str | 12 |
| broker ref | str | 10 |
| sum insured | dec | 15 |
| status code | code | 3 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| country code | code | 2 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| contact email | str | 80 |

Owner: Operations team.
