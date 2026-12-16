# Apac1Hull Statement

Finance reconciles the apac1hull statement totals against the ledger at the end of each period.
The nightly batch picks up open apac1hull statement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| hull ref | str | 10 |
| effective date | date | 8 |
| status code | code | 3 |
| rate pct | dec | 7 |
| port of loading | str | 5 |
| port of discharge | str | 5 |
| gross amount | dec | 15 |
| peril code | code | 4 |
| approved flag | bool | 1 |

Owner: Underwriting team.
