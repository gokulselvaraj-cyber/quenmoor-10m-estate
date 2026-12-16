# Levant Transit Excess

Finance reconciles the levant transit excess totals against the ledger at the end of each period.
Every change to a levant transit excess is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| transit ref | str | 10 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| vessel name | str | 40 |
| gross amount | dec | 15 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| created by | str | 12 |
| contact email | str | 80 |
| remarks | str | 120 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
