# Baltic Fleet Peril

The baltic fleet peril is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic fleet peril records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| fleet ref | str | 10 |
| rate pct | dec | 7 |
| cargo class | code | 4 |
| broker ref | str | 14 |
| country code | code | 2 |
| container count | int | 5 |
| effective date | date | 8 |
| vessel name | str | 40 |
| created by | str | 12 |
| deductible amount | dec | 15 |
| net amount | dec | 15 |

Owner: Operations team.
