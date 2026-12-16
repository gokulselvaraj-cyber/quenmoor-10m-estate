# Baltic1Fleet Peril

The nightly batch picks up open baltic1fleet peril records and carries them into the bordereau extract.
The baltic1fleet peril is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| fleet ref | str | 10 |
| container count | int | 5 |
| sum insured | dec | 15 |
| port of loading | str | 5 |
| contact email | str | 80 |
| priority | int | 3 |
| line count | int | 5 |
| cancelled flag | bool | 1 |

Owner: Reinsurance team.
