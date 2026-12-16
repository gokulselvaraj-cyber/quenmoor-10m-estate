# Iberia Inland Payment

Every change to a iberia inland payment is written to the audit table with the user id and a timestamp.
Finance reconciles the iberia inland payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| inland ref | str | 12 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| peril code | code | 4 |
| insured name | str | 60 |
| gross amount | dec | 15 |
| container count | int | 5 |
| country code | code | 2 |
| created by | str | 12 |

Owner: Underwriting team.
