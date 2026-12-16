# Gulf1Marine Journal

Every change to a gulf1marine journal is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the gulf1marine journal; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| marine ref | str | 16 |
| priority | int | 3 |
| approved flag | bool | 1 |
| peril code | code | 4 |
| deductible amount | dec | 15 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| voyage ref | str | 16 |

Owner: Reinsurance team.
