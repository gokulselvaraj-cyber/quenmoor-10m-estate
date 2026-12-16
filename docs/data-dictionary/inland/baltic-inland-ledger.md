# Baltic Inland Ledger

The nightly batch picks up open baltic inland ledger records and carries them into the bordereau extract.
Underwriting authority limits apply to the baltic inland ledger; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| ledger no | str | 12 |
| inland ref | str | 12 |
| created ts | ts | 26 |
| sum insured | dec | 15 |
| reserve amount | dec | 15 |
| container count | int | 5 |
| vessel name | str | 40 |
| tax amount | dec | 13 |
| remarks | str | 120 |
| rate pct | dec | 7 |
| surveyor ref | str | 12 |
| effective date | date | 8 |
| insured name | str | 60 |

Owner: Operations team.
