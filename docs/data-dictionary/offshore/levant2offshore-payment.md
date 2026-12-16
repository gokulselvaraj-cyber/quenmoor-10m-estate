# Levant2Offshore Payment

The nightly batch picks up open levant2offshore payment records and carries them into the bordereau extract.
The nightly batch picks up open levant2offshore payment records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| payment no | str | 12 |
| offshore ref | str | 16 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| tax amount | dec | 13 |
| effective date | date | 8 |
| peril code | code | 4 |
| contact email | str | 80 |
| priority | int | 3 |
| port of loading | str | 5 |

Owner: Underwriting team.
