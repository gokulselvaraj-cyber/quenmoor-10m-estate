# Apac1Storage Policy

Finance reconciles the apac1storage policy totals against the ledger at the end of each period.
The nightly batch picks up open apac1storage policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| storage ref | str | 16 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| effective date | date | 8 |
| rate pct | dec | 7 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| status code | code | 3 |
| created by | str | 12 |

Owner: Operations team.
