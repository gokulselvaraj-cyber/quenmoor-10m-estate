# Baltic Offshore Tariff

The nightly batch picks up open baltic offshore tariff records and carries them into the bordereau extract.
The nightly batch picks up open baltic offshore tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| offshore ref | str | 16 |
| tax amount | dec | 13 |
| port of loading | str | 5 |
| status code | code | 3 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| settlement date | date | 8 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| surveyor ref | str | 12 |
| approved flag | bool | 1 |
| insured name | str | 60 |

Owner: Finance team.
