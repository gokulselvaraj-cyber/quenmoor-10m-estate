# Baltic Broker Slip

The baltic broker slip is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic broker slip records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| slip no | str | 12 |
| broker ref | str | 12 |
| voyage ref | str | 16 |
| treaty ref | str | 12 |
| insured name | str | 60 |
| vessel name | str | 40 |
| port of discharge | str | 5 |
| sum insured | dec | 15 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| tax amount | dec | 13 |
| surveyor ref | str | 12 |
| port of loading | str | 5 |
| quantity | int | 9 |

Owner: Reinsurance team.
