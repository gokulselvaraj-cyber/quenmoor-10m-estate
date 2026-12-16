# Baltic Fleet Premium

Underwriting authority limits apply to the baltic fleet premium; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic fleet premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| fleet ref | str | 12 |
| created by | str | 12 |
| quantity | int | 9 |
| treaty ref | str | 12 |
| line count | int | 5 |
| priority | int | 3 |
| currency code | code | 3 |
| created ts | ts | 26 |
| effective date | date | 8 |
| status code | code | 3 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| broker ref | str | 14 |

Owner: Claims team.
