# Emea Transit Exclusion

The emea transit exclusion is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea transit exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| transit ref | str | 12 |
| broker ref | str | 14 |
| created ts | ts | 26 |
| insured name | str | 60 |
| effective date | date | 8 |
| deductible amount | dec | 15 |
| cancelled flag | bool | 1 |
| status code | code | 3 |

Owner: Claims team.
