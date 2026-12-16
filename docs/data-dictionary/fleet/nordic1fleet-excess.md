# Nordic1Fleet Excess

Underwriting authority limits apply to the nordic1fleet excess; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1fleet excess records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| excess no | str | 12 |
| fleet ref | str | 10 |
| lien flag | bool | 1 |
| remarks | str | 120 |
| country code | code | 2 |
| vessel name | str | 40 |
| cargo class | code | 4 |
| effective date | date | 8 |
| contact email | str | 80 |
| treaty ref | str | 12 |
| status code | code | 3 |
| quantity | int | 9 |

Owner: Reinsurance team.
