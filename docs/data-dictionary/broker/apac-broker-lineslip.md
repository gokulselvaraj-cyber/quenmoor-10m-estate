# Apac Broker Lineslip

Finance reconciles the apac broker lineslip totals against the ledger at the end of each period.
The nightly batch picks up open apac broker lineslip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| broker ref | str | 10 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| remarks | str | 120 |
| line count | int | 5 |
| voyage ref | str | 16 |
| rate pct | dec | 7 |
| port of discharge | str | 5 |

Owner: Finance team.
