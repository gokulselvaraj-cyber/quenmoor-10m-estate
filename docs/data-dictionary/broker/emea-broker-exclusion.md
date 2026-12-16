# Emea Broker Exclusion

The nightly batch picks up open emea broker exclusion records and carries them into the bordereau extract.
The nightly batch picks up open emea broker exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| broker ref | str | 12 |
| treaty ref | str | 12 |
| container count | int | 5 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| created by | str | 12 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| tax amount | dec | 13 |
| insured name | str | 60 |

Owner: Claims team.
