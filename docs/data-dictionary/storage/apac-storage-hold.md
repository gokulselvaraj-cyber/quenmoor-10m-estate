# Apac Storage Hold

Underwriting authority limits apply to the apac storage hold; amounts above the limit go to a referral queue.
Every change to a apac storage hold is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| hold no | str | 12 |
| storage ref | str | 12 |
| peril code | code | 4 |
| approved flag | bool | 1 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| cancelled flag | bool | 1 |
| treaty ref | str | 12 |
| surveyor ref | str | 12 |
| created ts | ts | 26 |

Owner: Reinsurance team.
