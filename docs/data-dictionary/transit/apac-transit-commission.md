# Apac Transit Commission

Underwriting authority limits apply to the apac transit commission; amounts above the limit go to a referral queue.
Finance reconciles the apac transit commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| transit ref | str | 16 |
| container count | int | 5 |
| port of loading | str | 5 |
| cancelled flag | bool | 1 |
| country code | code | 2 |
| line count | int | 5 |
| rate pct | dec | 7 |
| treaty ref | str | 12 |
| created by | str | 12 |

Owner: Claims team.
