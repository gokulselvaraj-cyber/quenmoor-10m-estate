# Baltic1Inland Insured

Finance reconciles the baltic1inland insured totals against the ledger at the end of each period.
Every change to a baltic1inland insured is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| insured no | str | 12 |
| inland ref | str | 12 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| sum insured | dec | 15 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| vessel name | str | 40 |
| container count | int | 5 |
| tax amount | dec | 13 |
| lien flag | bool | 1 |
| settlement date | date | 8 |

Owner: Reinsurance team.
