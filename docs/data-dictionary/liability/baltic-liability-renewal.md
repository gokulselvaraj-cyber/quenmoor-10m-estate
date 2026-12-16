# Baltic Liability Renewal

The baltic liability renewal is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic liability renewal records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| liability ref | str | 10 |
| updated ts | ts | 26 |
| port of discharge | str | 5 |
| insured name | str | 60 |
| contact email | str | 80 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| remarks | str | 120 |

Owner: Operations team.
