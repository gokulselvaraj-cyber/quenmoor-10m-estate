# Amer Broker Depot

The nightly batch picks up open amer broker depot records and carries them into the bordereau extract.
The nightly batch picks up open amer broker depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| broker ref | str | 12 |
| peril code | code | 4 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| voyage ref | str | 16 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |

Owner: Underwriting team.
