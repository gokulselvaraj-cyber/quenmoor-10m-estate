# Gulf Reinsurance Journal

Underwriting authority limits apply to the gulf reinsurance journal; amounts above the limit go to a referral queue.
The gulf reinsurance journal is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| journal no | str | 12 |
| reinsurance ref | str | 10 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |
| settlement date | date | 8 |
| vessel name | str | 40 |
| remarks | str | 120 |
| contact email | str | 80 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| currency code | code | 3 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
