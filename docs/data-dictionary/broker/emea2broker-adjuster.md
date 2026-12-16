# Emea2Broker Adjuster

The nightly batch picks up open emea2broker adjuster records and carries them into the bordereau extract.
The emea2broker adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| broker ref | str | 12 |
| lien flag | bool | 1 |
| settlement date | date | 8 |
| insured name | str | 60 |
| currency code | code | 3 |
| gross amount | dec | 15 |
| port of discharge | str | 5 |
| reserve amount | dec | 15 |
| port of loading | str | 5 |
| rate pct | dec | 7 |
| quantity | int | 9 |

Owner: Claims team.
