# Levant2Fleet Endorsement

Finance reconciles the levant2fleet endorsement totals against the ledger at the end of each period.
The levant2fleet endorsement is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| fleet ref | str | 16 |
| net amount | dec | 15 |
| quantity | int | 9 |
| contact email | str | 80 |
| status code | code | 3 |
| lien flag | bool | 1 |
| country code | code | 2 |
| vessel name | str | 40 |
| cargo class | code | 4 |

Owner: Underwriting team.
