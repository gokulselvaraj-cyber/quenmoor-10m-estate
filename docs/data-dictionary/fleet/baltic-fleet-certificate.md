# Baltic Fleet Certificate

The baltic fleet certificate is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open baltic fleet certificate records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| fleet ref | str | 16 |
| country code | code | 2 |
| port of loading | str | 5 |
| effective date | date | 8 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| quantity | int | 9 |
| settlement date | date | 8 |
| treaty ref | str | 12 |

Owner: Claims team.
