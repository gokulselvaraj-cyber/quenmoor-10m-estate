# Iberia1Liability Audit

The nightly batch picks up open iberia1liability audit records and carries them into the bordereau extract.
The nightly batch picks up open iberia1liability audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| liability ref | str | 10 |
| port of discharge | str | 5 |
| created ts | ts | 26 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| vessel name | str | 40 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| priority | int | 3 |
| broker ref | str | 14 |
| container count | int | 5 |
| peril code | code | 4 |

Owner: Operations team.
