# Iberia Fleet Payment

Finance reconciles the iberia fleet payment totals against the ledger at the end of each period.
Every change to a iberia fleet payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| fleet ref | str | 16 |
| tax amount | dec | 13 |
| cancelled flag | bool | 1 |
| voyage ref | str | 16 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| currency code | code | 3 |
| net amount | dec | 15 |

Owner: Underwriting team.
