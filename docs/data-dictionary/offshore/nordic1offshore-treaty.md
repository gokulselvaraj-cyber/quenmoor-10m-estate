# Nordic1Offshore Treaty

Finance reconciles the nordic1offshore treaty totals against the ledger at the end of each period.
Every change to a nordic1offshore treaty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| offshore ref | str | 12 |
| priority | int | 3 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| net amount | dec | 15 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| cargo class | code | 4 |
| vessel name | str | 40 |

Owner: Underwriting team.
