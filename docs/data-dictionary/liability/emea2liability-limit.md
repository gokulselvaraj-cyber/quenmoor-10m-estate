# Emea2Liability Limit

The nightly batch picks up open emea2liability limit records and carries them into the bordereau extract.
The emea2liability limit is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| limit no | str | 12 |
| liability ref | str | 16 |
| peril code | code | 4 |
| currency code | code | 3 |
| effective date | date | 8 |
| gross amount | dec | 15 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| approved flag | bool | 1 |
| broker ref | str | 14 |
| remarks | str | 120 |
| treaty ref | str | 12 |
| contact email | str | 80 |
| country code | code | 2 |

Owner: Reinsurance team.
