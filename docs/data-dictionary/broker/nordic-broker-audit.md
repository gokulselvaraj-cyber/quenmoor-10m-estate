# Nordic Broker Audit

Underwriting authority limits apply to the nordic broker audit; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic broker audit records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| audit no | str | 12 |
| broker ref | str | 10 |
| voyage ref | str | 16 |
| cancelled flag | bool | 1 |
| rate pct | dec | 7 |
| vessel name | str | 40 |
| quantity | int | 9 |
| cargo class | code | 4 |
| container count | int | 5 |
| priority | int | 3 |
| contact email | str | 80 |

Owner: Claims team.
