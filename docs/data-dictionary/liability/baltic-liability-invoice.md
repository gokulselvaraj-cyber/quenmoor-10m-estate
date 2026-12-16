# Baltic Liability Invoice

Underwriting authority limits apply to the baltic liability invoice; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic liability invoice records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| liability ref | str | 12 |
| updated ts | ts | 26 |
| gross weight kg | dec | 11 |
| reserve amount | dec | 15 |
| quantity | int | 9 |
| created ts | ts | 26 |
| net amount | dec | 15 |
| surveyor ref | str | 12 |
| gross amount | dec | 15 |
| effective date | date | 8 |

Owner: Reinsurance team.
