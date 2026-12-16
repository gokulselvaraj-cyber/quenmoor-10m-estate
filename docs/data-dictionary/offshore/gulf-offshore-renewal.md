# Gulf Offshore Renewal

Underwriting authority limits apply to the gulf offshore renewal; amounts above the limit go to a referral queue.
Every change to a gulf offshore renewal is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| renewal no | str | 12 |
| offshore ref | str | 10 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| gross weight kg | dec | 11 |
| effective date | date | 8 |
| country code | code | 2 |
| surveyor ref | str | 12 |
| priority | int | 3 |
| cancelled flag | bool | 1 |

Owner: Operations team.
