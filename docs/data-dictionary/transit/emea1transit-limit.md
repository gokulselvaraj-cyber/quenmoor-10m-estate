# Emea1Transit Limit

The nightly batch picks up open emea1transit limit records and carries them into the bordereau extract.
Finance reconciles the emea1transit limit totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| transit ref | str | 16 |
| priority | int | 3 |
| updated ts | ts | 26 |
| settlement date | date | 8 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| gross weight kg | dec | 11 |
| country code | code | 2 |
| cancelled flag | bool | 1 |

Owner: Finance team.
