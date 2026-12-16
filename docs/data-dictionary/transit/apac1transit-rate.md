# Apac1Transit Rate

The nightly batch picks up open apac1transit rate records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1transit rate; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| rate no | str | 12 |
| transit ref | str | 16 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| contact email | str | 80 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| peril code | code | 4 |
| currency code | code | 3 |
| container count | int | 5 |
| quantity | int | 9 |
| updated ts | ts | 26 |
| lien flag | bool | 1 |
| net amount | dec | 15 |

Owner: Reinsurance team.
