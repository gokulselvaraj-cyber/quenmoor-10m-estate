# Emea2Broker Limit

The emea2broker limit is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea2broker limit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| broker ref | str | 16 |
| created ts | ts | 26 |
| remarks | str | 120 |
| contact email | str | 80 |
| effective date | date | 8 |
| settlement date | date | 8 |
| surveyor ref | str | 12 |
| created by | str | 12 |
| cancelled flag | bool | 1 |
| country code | code | 2 |

Owner: Underwriting team.
