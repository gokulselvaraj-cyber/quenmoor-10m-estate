# Gulf Cargo Statement

The nightly batch picks up open gulf cargo statement records and carries them into the bordereau extract.
Underwriting authority limits apply to the gulf cargo statement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| statement no | str | 12 |
| cargo ref | str | 10 |
| settlement date | date | 8 |
| port of discharge | str | 5 |
| remarks | str | 120 |
| sum insured | dec | 15 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| rate pct | dec | 7 |

Owner: Reinsurance team.
