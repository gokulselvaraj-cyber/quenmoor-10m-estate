# Nordic Inland Endorsement

The nordic inland endorsement is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the nordic inland endorsement; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| endorsement no | str | 12 |
| inland ref | str | 16 |
| vessel name | str | 40 |
| quantity | int | 9 |
| surveyor ref | str | 12 |
| settlement date | date | 8 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| line count | int | 5 |
| container count | int | 5 |
| contact email | str | 80 |
| created by | str | 12 |

Owner: Reinsurance team.
