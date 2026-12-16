# Emea Reinsurance Payment

The nightly batch picks up open emea reinsurance payment records and carries them into the bordereau extract.
The nightly batch picks up open emea reinsurance payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| reinsurance ref | str | 10 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| port of loading | str | 5 |
| container count | int | 5 |
| contact email | str | 80 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |

Owner: Operations team.
