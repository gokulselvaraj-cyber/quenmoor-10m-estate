# Gulf1Liability Manifest

Underwriting authority limits apply to the gulf1liability manifest; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf1liability manifest records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| liability ref | str | 10 |
| status code | code | 3 |
| vessel name | str | 40 |
| priority | int | 3 |
| country code | code | 2 |
| peril code | code | 4 |
| remarks | str | 120 |
| gross weight kg | dec | 11 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |

Owner: Claims team.
