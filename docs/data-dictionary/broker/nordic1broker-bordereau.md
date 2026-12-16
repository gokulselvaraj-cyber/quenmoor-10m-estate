# Nordic1Broker Bordereau

Underwriting authority limits apply to the nordic1broker bordereau; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1broker bordereau records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| bordereau no | str | 12 |
| broker ref | str | 10 |
| cargo class | code | 4 |
| effective date | date | 8 |
| created by | str | 12 |
| vessel name | str | 40 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| remarks | str | 120 |
| net amount | dec | 15 |
| approved flag | bool | 1 |

Owner: Reinsurance team.
