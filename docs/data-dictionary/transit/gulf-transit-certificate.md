# Gulf Transit Certificate

The gulf transit certificate is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the gulf transit certificate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| certificate no | str | 12 |
| transit ref | str | 10 |
| expiry date | date | 8 |
| net amount | dec | 15 |
| treaty ref | str | 12 |
| quantity | int | 9 |
| effective date | date | 8 |
| gross weight kg | dec | 11 |
| line count | int | 5 |
| surveyor ref | str | 12 |
| remarks | str | 120 |

Owner: Underwriting team.
