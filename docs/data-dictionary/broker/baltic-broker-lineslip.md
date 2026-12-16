# Baltic Broker Lineslip

The baltic broker lineslip is created when the broker binds cover and is closed once the final settlement is posted.
The baltic broker lineslip is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| broker ref | str | 16 |
| insured name | str | 60 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| settlement date | date | 8 |
| contact email | str | 80 |
| gross amount | dec | 15 |
| gross weight kg | dec | 11 |
| peril code | code | 4 |
| net amount | dec | 15 |
| updated ts | ts | 26 |
| surveyor ref | str | 12 |
| effective date | date | 8 |

Owner: Operations team.
