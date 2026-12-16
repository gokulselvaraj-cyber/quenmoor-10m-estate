# Emea2Broker Exclusion

The emea2broker exclusion is created when the broker binds cover and is closed once the final settlement is posted.
The nightly batch picks up open emea2broker exclusion records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| exclusion no | str | 12 |
| broker ref | str | 12 |
| contact email | str | 80 |
| vessel name | str | 40 |
| quantity | int | 9 |
| currency code | code | 3 |
| expiry date | date | 8 |
| tax amount | dec | 13 |
| cargo class | code | 4 |
| effective date | date | 8 |
| approved flag | bool | 1 |

Owner: Finance team.
