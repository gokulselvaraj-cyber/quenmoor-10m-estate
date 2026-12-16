# Emea Reinsurance Commission

Every change to a emea reinsurance commission is written to the audit table with the user id and a timestamp.
Finance reconciles the emea reinsurance commission totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| commission no | str | 12 |
| reinsurance ref | str | 10 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| port of discharge | str | 5 |
| priority | int | 3 |
| sum insured | dec | 15 |
| port of loading | str | 5 |

Owner: Finance team.
