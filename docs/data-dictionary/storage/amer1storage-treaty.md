# Amer1Storage Treaty

Underwriting authority limits apply to the amer1storage treaty; amounts above the limit go to a referral queue.
The nightly batch picks up open amer1storage treaty records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| treaty no | str | 12 |
| storage ref | str | 12 |
| priority | int | 3 |
| currency code | code | 3 |
| status code | code | 3 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| cancelled flag | bool | 1 |
| container count | int | 5 |
| quantity | int | 9 |
| created by | str | 12 |

Owner: Reinsurance team.
