# Apac Broker Exclusion

The nightly batch picks up open apac broker exclusion records and carries them into the bordereau extract.
The nightly batch picks up open apac broker exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| broker ref | str | 16 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| insured name | str | 60 |
| updated ts | ts | 26 |
| peril code | code | 4 |
| voyage ref | str | 16 |
| container count | int | 5 |
| cargo class | code | 4 |

Owner: Reinsurance team.
