# Baltic Liability Policy

Underwriting authority limits apply to the baltic liability policy; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic liability policy records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| policy no | str | 12 |
| liability ref | str | 10 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| surveyor ref | str | 12 |
| container count | int | 5 |
| cancelled flag | bool | 1 |
| reserve amount | dec | 15 |
| gross weight kg | dec | 11 |
| quantity | int | 9 |
| priority | int | 3 |

Owner: Reinsurance team.
