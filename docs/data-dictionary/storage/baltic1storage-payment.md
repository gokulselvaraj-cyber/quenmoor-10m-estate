# Baltic1Storage Payment

Every change to a baltic1storage payment is written to the audit table with the user id and a timestamp.
Finance reconciles the baltic1storage payment totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| storage ref | str | 12 |
| reserve amount | dec | 15 |
| currency code | code | 3 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| created ts | ts | 26 |
| line count | int | 5 |
| updated ts | ts | 26 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| sum insured | dec | 15 |

Owner: Underwriting team.
