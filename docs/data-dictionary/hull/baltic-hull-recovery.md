# Baltic Hull Recovery

The nightly batch picks up open baltic hull recovery records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic hull recovery; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| recovery no | str | 12 |
| hull ref | str | 10 |
| broker ref | str | 14 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| expiry date | date | 8 |
| created ts | ts | 26 |
| cargo class | code | 4 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
