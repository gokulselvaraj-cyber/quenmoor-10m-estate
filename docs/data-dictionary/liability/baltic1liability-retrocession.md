# Baltic1Liability Retrocession

Finance reconciles the baltic1liability retrocession totals against the ledger at the end of each period.
Every change to a baltic1liability retrocession is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| liability ref | str | 12 |
| created ts | ts | 26 |
| updated ts | ts | 26 |
| tax amount | dec | 13 |
| net amount | dec | 15 |
| gross amount | dec | 15 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |
| peril code | code | 4 |
| contact email | str | 80 |
| cargo class | code | 4 |
| remarks | str | 120 |

Owner: Claims team.
