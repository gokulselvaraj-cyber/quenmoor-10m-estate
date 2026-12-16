# Iberia Broker Recovery

The nightly batch picks up open iberia broker recovery records and carries them into the bordereau extract.
Finance reconciles the iberia broker recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| broker ref | str | 16 |
| container count | int | 5 |
| port of discharge | str | 5 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| status code | code | 3 |
| contact email | str | 80 |

Owner: Underwriting team.
