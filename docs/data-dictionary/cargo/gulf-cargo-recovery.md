# Gulf Cargo Recovery

Underwriting authority limits apply to the gulf cargo recovery; amounts above the limit go to a referral queue.
The nightly batch picks up open gulf cargo recovery records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| cargo ref | str | 12 |
| priority | int | 3 |
| surveyor ref | str | 12 |
| line count | int | 5 |
| reserve amount | dec | 15 |
| created by | str | 12 |
| gross amount | dec | 15 |
| rate pct | dec | 7 |
| remarks | str | 120 |
| container count | int | 5 |

Owner: Claims team.
