# Baltic1Project Renewal

The nightly batch picks up open baltic1project renewal records and carries them into the bordereau extract.
Finance reconciles the baltic1project renewal totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| project ref | str | 12 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| remarks | str | 120 |
| country code | code | 2 |
| port of loading | str | 5 |
| status code | code | 3 |
| rate pct | dec | 7 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| created by | str | 12 |

Owner: Operations team.
