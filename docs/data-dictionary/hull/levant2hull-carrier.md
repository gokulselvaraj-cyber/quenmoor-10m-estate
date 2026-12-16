# Levant2Hull Carrier

Finance reconciles the levant2hull carrier totals against the ledger at the end of each period.
Every change to a levant2hull carrier is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| carrier no | str | 12 |
| hull ref | str | 16 |
| gross weight kg | dec | 11 |
| treaty ref | str | 12 |
| created by | str | 12 |
| updated ts | ts | 26 |
| currency code | code | 3 |
| container count | int | 5 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
