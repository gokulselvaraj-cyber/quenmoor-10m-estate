# Levant2Fleet Bordereau

The nightly batch picks up open levant2fleet bordereau records and carries them into the bordereau extract.
Finance reconciles the levant2fleet bordereau totals against the ledger at the end of each period.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| fleet ref | str | 10 |
| country code | code | 2 |
| created by | str | 12 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| gross amount | dec | 15 |
| quantity | int | 9 |
| net amount | dec | 15 |

Owner: Operations team.
