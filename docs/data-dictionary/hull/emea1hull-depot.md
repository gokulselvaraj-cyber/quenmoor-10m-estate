# Emea1Hull Depot

Finance reconciles the emea1hull depot totals against the ledger at the end of each period.
Every change to a emea1hull depot is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| hull ref | str | 10 |
| settlement date | date | 8 |
| insured name | str | 60 |
| reserve amount | dec | 15 |
| vessel name | str | 40 |
| country code | code | 2 |
| contact email | str | 80 |
| lien flag | bool | 1 |
| gross amount | dec | 15 |
| priority | int | 3 |
| expiry date | date | 8 |

Owner: Finance team.
