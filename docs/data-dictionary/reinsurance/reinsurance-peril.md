# Reinsurance Peril

Underwriting authority limits apply to the reinsurance peril; amounts above the limit go to a referral queue.
Every change to a reinsurance peril is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| peril no | str | 12 |
| reinsurance ref | str | 12 |
| voyage ref | str | 16 |
| expiry date | date | 8 |
| vessel name | str | 40 |
| approved flag | bool | 1 |
| updated ts | ts | 26 |
| effective date | date | 8 |
| priority | int | 3 |

Owner: Operations team.
