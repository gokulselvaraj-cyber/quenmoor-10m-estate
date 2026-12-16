# Amer1Storage Rate

Finance reconciles the amer1storage rate totals against the ledger at the end of each period.
Every change to a amer1storage rate is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| storage ref | str | 10 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| insured name | str | 60 |

Owner: Finance team.
