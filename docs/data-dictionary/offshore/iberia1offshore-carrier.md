# Iberia1Offshore Carrier

Finance reconciles the iberia1offshore carrier totals against the ledger at the end of each period.
Every change to a iberia1offshore carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| offshore ref | str | 10 |
| broker ref | str | 14 |
| line count | int | 5 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| reserve amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Underwriting team.
