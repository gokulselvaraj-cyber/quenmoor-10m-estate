# Apac1Reinsurance Clause

Underwriting authority limits apply to the apac1reinsurance clause; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1reinsurance clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| reinsurance ref | str | 12 |
| updated ts | ts | 26 |
| rate pct | dec | 7 |
| quantity | int | 9 |
| lien flag | bool | 1 |
| cargo class | code | 4 |
| gross amount | dec | 15 |
| contact email | str | 80 |

Owner: Reinsurance team.
