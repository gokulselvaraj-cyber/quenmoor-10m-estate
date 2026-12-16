# Nordic Transit Document

Every change to a nordic transit document is written to the audit table with the user id and a timestamp.
Finance reconciles the nordic transit document totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| document no | str | 12 |
| transit ref | str | 12 |
| priority | int | 3 |
| container count | int | 5 |
| lien flag | bool | 1 |
| created by | str | 12 |
| contact email | str | 80 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| tax amount | dec | 13 |

Owner: Claims team.
