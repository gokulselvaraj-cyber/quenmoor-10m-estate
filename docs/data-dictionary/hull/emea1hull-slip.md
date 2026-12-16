# Emea1Hull Slip

Underwriting authority limits apply to the emea1hull slip; amounts above the limit go to a referral queue.
Finance reconciles the emea1hull slip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| hull ref | str | 12 |
| peril code | code | 4 |
| status code | code | 3 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| container count | int | 5 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| sum insured | dec | 15 |

Owner: Operations team.
