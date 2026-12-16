# Nordic Storage Clause

The nightly batch picks up open nordic storage clause records and carries them into the bordereau extract.
Underwriting authority limits apply to the nordic storage clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| storage ref | str | 10 |
| created by | str | 12 |
| effective date | date | 8 |
| updated ts | ts | 26 |
| broker ref | str | 14 |
| treaty ref | str | 12 |
| cargo class | code | 4 |
| currency code | code | 3 |
| line count | int | 5 |

Owner: Underwriting team.
