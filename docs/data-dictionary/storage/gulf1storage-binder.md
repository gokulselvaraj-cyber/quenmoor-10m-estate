# Gulf1Storage Binder

The nightly batch picks up open gulf1storage binder records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf1storage binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| storage ref | str | 12 |
| line count | int | 5 |
| remarks | str | 120 |
| net amount | dec | 15 |
| deductible amount | dec | 15 |
| created by | str | 12 |
| country code | code | 2 |
| container count | int | 5 |
| priority | int | 3 |

Owner: Operations team.
