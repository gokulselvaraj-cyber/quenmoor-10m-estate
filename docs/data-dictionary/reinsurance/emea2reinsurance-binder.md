# Emea2Reinsurance Binder

Finance reconciles the emea2reinsurance binder totals against the ledger at the end of each period.
Every change to a emea2reinsurance binder is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| reinsurance ref | str | 10 |
| peril code | code | 4 |
| port of discharge | str | 5 |
| priority | int | 3 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| country code | code | 2 |

Owner: Finance team.
