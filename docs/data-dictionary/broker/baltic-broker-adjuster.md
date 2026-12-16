# Baltic Broker Adjuster

The nightly batch picks up open baltic broker adjuster records and carries them into the bordereau extract.
The baltic broker adjuster is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| broker ref | str | 10 |
| lien flag | bool | 1 |
| updated ts | ts | 26 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| settlement date | date | 8 |
| status code | code | 3 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |

Owner: Reinsurance team.
