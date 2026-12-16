# Amer1Marine Excess

Finance reconciles the amer1marine excess totals against the ledger at the end of each period.
Every change to a amer1marine excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| marine ref | str | 10 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| line count | int | 5 |
| cargo class | code | 4 |
| created by | str | 12 |
| sum insured | dec | 15 |
| tax amount | dec | 13 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| peril code | code | 4 |
| deductible amount | dec | 15 |

Owner: Claims team.
