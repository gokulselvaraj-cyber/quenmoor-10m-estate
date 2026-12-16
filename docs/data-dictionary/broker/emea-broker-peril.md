# Emea Broker Peril

The nightly batch picks up open emea broker peril records and carries them into the bordereau extract.
The nightly batch picks up open emea broker peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| broker ref | str | 16 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| container count | int | 5 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| net amount | dec | 15 |
| remarks | str | 120 |
| status code | code | 3 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| rate pct | dec | 7 |

Owner: Finance team.
