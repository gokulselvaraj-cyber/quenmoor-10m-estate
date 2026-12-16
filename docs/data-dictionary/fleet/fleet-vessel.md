# Fleet Vessel

The nightly batch picks up open fleet vessel records and carries them into the bordereau extract.
The fleet vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| fleet ref | str | 12 |
| effective date | date | 8 |
| sum insured | dec | 15 |
| insured name | str | 60 |
| gross weight kg | dec | 11 |
| port of discharge | str | 5 |
| approved flag | bool | 1 |
| contact email | str | 80 |
| broker ref | str | 14 |

Owner: Finance team.
