# Nordic Marine Incident

The nordic marine incident is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open nordic marine incident records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| incident no | str | 12 |
| marine ref | str | 12 |
| container count | int | 5 |
| expiry date | date | 8 |
| status code | code | 3 |
| line count | int | 5 |
| cancelled flag | bool | 1 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| vessel name | str | 40 |
| effective date | date | 8 |
| cargo class | code | 4 |

Owner: Underwriting team.
