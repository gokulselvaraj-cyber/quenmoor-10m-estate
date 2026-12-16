# Emea2Liability Manifest

The nightly batch picks up open emea2liability manifest records and carries them into the bordereau extract.
Underwriting authority limits apply to the emea2liability manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| liability ref | str | 12 |
| line count | int | 5 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| container count | int | 5 |
| currency code | code | 3 |
| remarks | str | 120 |
| approved flag | bool | 1 |

Owner: Operations team.
