# Nordic Fleet Settlement

Underwriting authority limits apply to the nordic fleet settlement; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic fleet settlement records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| fleet ref | str | 10 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| vessel name | str | 40 |
| remarks | str | 120 |
| created by | str | 12 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |
| quantity | int | 9 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
