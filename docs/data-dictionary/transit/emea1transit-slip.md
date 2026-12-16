# Emea1Transit Slip

The nightly batch picks up open emea1transit slip records and carries them into the bordereau extract.
The nightly batch picks up open emea1transit slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| transit ref | str | 12 |
| currency code | code | 3 |
| port of loading | str | 5 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| remarks | str | 120 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| net amount | dec | 15 |

Owner: Finance team.
