# Amer Reinsurance Exposure

Finance reconciles the amer reinsurance exposure totals against the ledger at the end of each period.
Every change to a amer reinsurance exposure is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| exposure no | str | 12 |
| reinsurance ref | str | 16 |
| created by | str | 12 |
| cargo class | code | 4 |
| remarks | str | 120 |
| country code | code | 2 |
| contact email | str | 80 |
| vessel name | str | 40 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| cancelled flag | bool | 1 |

Owner: Finance team.
