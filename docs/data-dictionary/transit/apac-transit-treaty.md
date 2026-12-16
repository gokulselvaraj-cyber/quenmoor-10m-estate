# Apac Transit Treaty

Finance reconciles the apac transit treaty totals against the ledger at the end of each period.
Every change to a apac transit treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| transit ref | str | 10 |
| vessel name | str | 40 |
| broker ref | str | 14 |
| priority | int | 3 |
| peril code | code | 4 |
| rate pct | dec | 7 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| sum insured | dec | 15 |

Owner: Finance team.
