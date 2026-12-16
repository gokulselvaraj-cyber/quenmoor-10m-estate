# Baltic Liability Ledger

Underwriting authority limits apply to the baltic liability ledger; amounts above the limit go to a referral queue.
The nightly batch picks up open baltic liability ledger records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| liability ref | str | 16 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| remarks | str | 120 |
| voyage ref | str | 16 |
| gross amount | dec | 15 |
| vessel name | str | 40 |
| deductible amount | dec | 15 |
| created ts | ts | 26 |
| expiry date | date | 8 |
| port of loading | str | 5 |

Owner: Operations team.
