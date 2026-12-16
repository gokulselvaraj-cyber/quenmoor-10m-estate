# Gulf1Transit Lineslip

The nightly batch picks up open gulf1transit lineslip records and carries them into the bordereau extract.
Finance reconciles the gulf1transit lineslip totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| transit ref | str | 10 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| line count | int | 5 |
| net amount | dec | 15 |
| status code | code | 3 |
| currency code | code | 3 |
| port of discharge | str | 5 |
| vessel name | str | 40 |

Owner: Claims team.
