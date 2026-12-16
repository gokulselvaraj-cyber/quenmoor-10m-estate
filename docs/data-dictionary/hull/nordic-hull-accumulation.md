# Nordic Hull Accumulation

Underwriting authority limits apply to the nordic hull accumulation; amounts above the limit go to a referral queue.
The nordic hull accumulation is created when the broker binds cover and is closed once the final settlement is posted.

| Field | Type | Length |
|---|---|---|
| accumulation no | str | 12 |
| hull ref | str | 12 |
| broker ref | str | 14 |
| effective date | date | 8 |
| lien flag | bool | 1 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| net amount | dec | 15 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| line count | int | 5 |

Owner: Reinsurance team.
