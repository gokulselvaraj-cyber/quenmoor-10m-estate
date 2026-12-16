# Amer1Transit Lineslip

Underwriting authority limits apply to the amer1transit lineslip; amounts above the limit go to a referral queue.
Finance reconciles the amer1transit lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| transit ref | str | 12 |
| settlement date | date | 8 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| approved flag | bool | 1 |
| rate pct | dec | 7 |
| cancelled flag | bool | 1 |
| port of loading | str | 5 |
| effective date | date | 8 |
| cargo class | code | 4 |

Owner: Reinsurance team.
