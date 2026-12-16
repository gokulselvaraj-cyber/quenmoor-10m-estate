# Amer1Offshore Tariff

The nightly batch picks up open amer1offshore tariff records and carries them into the bordereau extract.
Finance reconciles the amer1offshore tariff totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| offshore ref | str | 16 |
| cargo class | code | 4 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| vessel name | str | 40 |
| updated ts | ts | 26 |
| created by | str | 12 |

Owner: Reinsurance team.
