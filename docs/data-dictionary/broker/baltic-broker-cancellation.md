# Baltic Broker Cancellation

The baltic broker cancellation is created when the broker binds cover and is closed once the final settlement is posted.
The baltic broker cancellation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| cancellation no | str | 12 |
| broker ref | str | 10 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| cargo class | code | 4 |
| voyage ref | str | 16 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| lien flag | bool | 1 |
| contact email | str | 80 |
| settlement date | date | 8 |
| port of loading | str | 5 |
| sum insured | dec | 15 |

Owner: Reinsurance team.
