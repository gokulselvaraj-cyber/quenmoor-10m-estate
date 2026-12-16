# Hull Retrocession

The nightly batch picks up open hull retrocession records and carries them into the bordereau extract.
Underwriting authority limits apply to the hull retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| hull ref | str | 16 |
| cargo class | code | 4 |
| expiry date | date | 8 |
| remarks | str | 120 |
| net amount | dec | 15 |
| rate pct | dec | 7 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| priority | int | 3 |
| gross amount | dec | 15 |
| created by | str | 12 |

Owner: Claims team.
