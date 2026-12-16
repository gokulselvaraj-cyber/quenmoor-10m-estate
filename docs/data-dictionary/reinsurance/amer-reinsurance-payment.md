# Amer Reinsurance Payment

Finance reconciles the amer reinsurance payment totals against the ledger at the end of each period.
Every change to a amer reinsurance payment is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| reinsurance ref | str | 10 |
| rate pct | dec | 7 |
| status code | code | 3 |
| voyage ref | str | 16 |
| cargo class | code | 4 |
| surveyor ref | str | 12 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| container count | int | 5 |
| quantity | int | 9 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
