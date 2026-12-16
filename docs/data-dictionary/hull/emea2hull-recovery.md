# Emea2Hull Recovery

Underwriting authority limits apply to the emea2hull recovery; amounts above the limit go to a referral queue.
Finance reconciles the emea2hull recovery totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| hull ref | str | 12 |
| gross amount | dec | 15 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| country code | code | 2 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| net amount | dec | 15 |
| line count | int | 5 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |

Owner: Operations team.
