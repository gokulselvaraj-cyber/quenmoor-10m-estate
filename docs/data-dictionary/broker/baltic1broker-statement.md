# Baltic1Broker Statement

Finance reconciles the baltic1broker statement totals against the ledger at the end of each period.
Every change to a baltic1broker statement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| broker ref | str | 16 |
| vessel name | str | 40 |
| surveyor ref | str | 12 |
| status code | code | 3 |
| voyage ref | str | 16 |
| sum insured | dec | 15 |
| container count | int | 5 |
| net amount | dec | 15 |
| currency code | code | 3 |
| lien flag | bool | 1 |
| expiry date | date | 8 |

Owner: Claims team.
