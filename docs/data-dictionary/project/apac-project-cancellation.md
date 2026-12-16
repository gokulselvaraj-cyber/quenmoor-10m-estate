# Apac Project Cancellation

Finance reconciles the apac project cancellation totals against the ledger at the end of each period.
Underwriting authority limits apply to the apac project cancellation; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| project ref | str | 16 |
| port of discharge | str | 5 |
| created by | str | 12 |
| container count | int | 5 |
| priority | int | 3 |
| status code | code | 3 |
| expiry date | date | 8 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| tax amount | dec | 13 |

Owner: Claims team.
