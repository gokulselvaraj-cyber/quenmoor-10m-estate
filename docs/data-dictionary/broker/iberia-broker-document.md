# Iberia Broker Document

Finance reconciles the iberia broker document totals against the ledger at the end of each period.
The nightly batch picks up open iberia broker document records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| broker ref | str | 10 |
| expiry date | date | 8 |
| gross weight kg | dec | 11 |
| rate pct | dec | 7 |
| effective date | date | 8 |
| vessel name | str | 40 |
| lien flag | bool | 1 |
| port of discharge | str | 5 |
| updated ts | ts | 26 |
| country code | code | 2 |
| remarks | str | 120 |
| peril code | code | 4 |

Owner: Underwriting team.
