# Amer Reinsurance Peril

The nightly batch picks up open amer reinsurance peril records and carries them into the bordereau extract.
The amer reinsurance peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| reinsurance ref | str | 12 |
| cancelled flag | bool | 1 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| effective date | date | 8 |
| container count | int | 5 |
| settlement date | date | 8 |
| voyage ref | str | 16 |
| net amount | dec | 15 |
| port of discharge | str | 5 |

Owner: Claims team.
