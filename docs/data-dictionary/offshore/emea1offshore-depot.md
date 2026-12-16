# Emea1Offshore Depot

Finance reconciles the emea1offshore depot totals against the ledger at the end of each period.
The nightly batch picks up open emea1offshore depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| offshore ref | str | 16 |
| expiry date | date | 8 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| port of loading | str | 5 |
| settlement date | date | 8 |
| peril code | code | 4 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |

Owner: Reinsurance team.
