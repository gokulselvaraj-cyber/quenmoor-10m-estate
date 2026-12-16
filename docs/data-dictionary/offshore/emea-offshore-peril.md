# Emea Offshore Peril

Finance reconciles the emea offshore peril totals against the ledger at the end of each period.
The nightly batch picks up open emea offshore peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| offshore ref | str | 10 |
| net amount | dec | 15 |
| settlement date | date | 8 |
| line count | int | 5 |
| broker ref | str | 14 |
| port of loading | str | 5 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| peril code | code | 4 |

Owner: Reinsurance team.
