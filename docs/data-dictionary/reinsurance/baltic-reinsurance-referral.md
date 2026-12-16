# Baltic Reinsurance Referral

Underwriting authority limits apply to the baltic reinsurance referral; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic reinsurance referral records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| referral no | str | 12 |
| reinsurance ref | str | 16 |
| treaty ref | str | 12 |
| cancelled flag | bool | 1 |
| contact email | str | 80 |
| priority | int | 3 |
| remarks | str | 120 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| expiry date | date | 8 |
| container count | int | 5 |
| surveyor ref | str | 12 |
| created by | str | 12 |

Owner: Claims team.
