# Emea2Offshore Vessel

The nightly batch picks up open emea2offshore vessel records and carries them into the bordereau extract.
The emea2offshore vessel is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| vessel no | str | 12 |
| offshore ref | str | 10 |
| effective date | date | 8 |
| currency code | code | 3 |
| treaty ref | str | 12 |
| line count | int | 5 |
| status code | code | 3 |
| port of loading | str | 5 |
| insured name | str | 60 |

Owner: Reinsurance team.
