# Gulf1Broker Manifest

Every change to a gulf1broker manifest is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1broker manifest; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| manifest no | str | 12 |
| broker ref | str | 12 |
| priority | int | 3 |
| voyage ref | str | 16 |
| peril code | code | 4 |
| contact email | str | 80 |
| country code | code | 2 |
| approved flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Reinsurance team.
