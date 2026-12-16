# Emea2Inland Document

The nightly batch picks up open emea2inland document records and carries them into the bordereau extract.
Finance reconciles the emea2inland document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| inland ref | str | 16 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| country code | code | 2 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| quantity | int | 9 |

Owner: Finance team.
