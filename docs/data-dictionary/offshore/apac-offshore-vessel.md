# Apac Offshore Vessel

The nightly batch picks up open apac offshore vessel records and carries them into the bordereau extract.
Finance reconciles the apac offshore vessel totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| offshore ref | str | 12 |
| status code | code | 3 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| settlement date | date | 8 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| broker ref | str | 14 |
| lien flag | bool | 1 |
| country code | code | 2 |
| cancelled flag | bool | 1 |
| net amount | dec | 15 |

Owner: Reinsurance team.
