# Emea1Offshore Excess

The nightly batch picks up open emea1offshore excess records and carries them into the bordereau extract.
The emea1offshore excess is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| offshore ref | str | 16 |
| expiry date | date | 8 |
| contact email | str | 80 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| priority | int | 3 |
| country code | code | 2 |
| quantity | int | 9 |
| status code | code | 3 |

Owner: Claims team.
