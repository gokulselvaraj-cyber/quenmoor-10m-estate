# Baltic1Inland Adjuster

Every change to a baltic1inland adjuster is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1inland adjuster totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| inland ref | str | 10 |
| priority | int | 3 |
| expiry date | date | 8 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| status code | code | 3 |
| vessel name | str | 40 |
| voyage ref | str | 16 |
| remarks | str | 120 |

Owner: Underwriting team.
