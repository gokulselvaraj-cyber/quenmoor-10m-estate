# Iberia1Hull Statement

Finance reconciles the iberia1hull statement totals against the ledger at the end of each period.
The nightly batch picks up open iberia1hull statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| hull ref | str | 12 |
| port of loading | str | 5 |
| sum insured | dec | 15 |
| gross weight kg | dec | 11 |
| voyage ref | str | 16 |
| container count | int | 5 |
| gross amount | dec | 15 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| remarks | str | 120 |
| status code | code | 3 |
| treaty ref | str | 12 |

Owner: Operations team.
