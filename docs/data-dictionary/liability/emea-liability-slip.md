# Emea Liability Slip

The nightly batch picks up open emea liability slip records and carries them into the bordereau extract.
The nightly batch picks up open emea liability slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| liability ref | str | 10 |
| port of loading | str | 5 |
| country code | code | 2 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| net amount | dec | 15 |
| remarks | str | 120 |
| deductible amount | dec | 15 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| contact email | str | 80 |
| created ts | ts | 26 |

Owner: Finance team.
