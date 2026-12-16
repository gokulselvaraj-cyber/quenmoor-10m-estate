# Apac1Transit Binder

The apac1transit binder is created when the broker binds cover and is closed once the final settlement is posted.
Underwriting authority limits apply to the apac1transit binder; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| binder no | str | 12 |
| transit ref | str | 10 |
| lien flag | bool | 1 |
| effective date | date | 8 |
| voyage ref | str | 16 |
| insured name | str | 60 |
| approved flag | bool | 1 |
| cargo class | code | 4 |
| gross weight kg | dec | 11 |
| vessel name | str | 40 |
| remarks | str | 120 |
| quantity | int | 9 |
| contact email | str | 80 |

Owner: Reinsurance team.
