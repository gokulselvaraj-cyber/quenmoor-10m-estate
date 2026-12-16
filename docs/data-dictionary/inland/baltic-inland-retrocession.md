# Baltic Inland Retrocession

Finance reconciles the baltic inland retrocession totals against the ledger at the end of each period.
Underwriting authority limits apply to the baltic inland retrocession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| retrocession no | str | 12 |
| inland ref | str | 10 |
| quantity | int | 9 |
| effective date | date | 8 |
| insured name | str | 60 |
| deductible amount | dec | 15 |
| expiry date | date | 8 |
| lien flag | bool | 1 |
| surveyor ref | str | 12 |

Owner: Underwriting team.
