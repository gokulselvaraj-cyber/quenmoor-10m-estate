# Liability Coverage

The nightly batch picks up open liability coverage records and carries them into the bordereau extract.
Underwriting authority limits apply to the liability coverage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| coverage no | str | 12 |
| liability ref | str | 10 |
| effective date | date | 8 |
| remarks | str | 120 |
| status code | code | 3 |
| broker ref | str | 14 |
| cancelled flag | bool | 1 |
| gross amount | dec | 15 |
| updated ts | ts | 26 |
| voyage ref | str | 16 |

Owner: Claims team.
