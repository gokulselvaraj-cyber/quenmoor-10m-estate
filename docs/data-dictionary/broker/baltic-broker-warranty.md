# Baltic Broker Warranty

The baltic broker warranty is created when the broker binds cover and is closed once the final settlement is posted.
Every change to a baltic broker warranty is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| warranty no | str | 12 |
| broker ref | str | 16 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| created by | str | 12 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| status code | code | 3 |
| treaty ref | str | 12 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
