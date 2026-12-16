# Baltic Reinsurance Voyage

Underwriting authority limits apply to the baltic reinsurance voyage; amounts above the limit go to a referral queue.
Every change to a baltic reinsurance voyage is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| reinsurance ref | str | 12 |
| voyage ref | str | 16 |
| contact email | str | 80 |
| expiry date | date | 8 |
| container count | int | 5 |
| approved flag | bool | 1 |
| status code | code | 3 |
| gross amount | dec | 15 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| cancelled flag | bool | 1 |
| broker ref | str | 14 |
| cargo class | code | 4 |

Owner: Claims team.
