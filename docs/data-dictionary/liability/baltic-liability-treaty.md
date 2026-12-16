# Baltic Liability Treaty

The baltic liability treaty is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic liability treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| liability ref | str | 12 |
| deductible amount | dec | 15 |
| vessel name | str | 40 |
| remarks | str | 120 |
| lien flag | bool | 1 |
| created ts | ts | 26 |
| status code | code | 3 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| created by | str | 12 |

Owner: Finance team.
