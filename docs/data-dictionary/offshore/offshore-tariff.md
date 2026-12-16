# Offshore Tariff

The nightly batch picks up open offshore tariff records and carries them into the bordereau extract.
The nightly batch picks up open offshore tariff records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| tariff no | str | 12 |
| offshore ref | str | 10 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| container count | int | 5 |
| tax amount | dec | 13 |
| updated ts | ts | 26 |
| expiry date | date | 8 |
| line count | int | 5 |
| vessel name | str | 40 |
| contact email | str | 80 |
| broker ref | str | 14 |

Owner: Underwriting team.
