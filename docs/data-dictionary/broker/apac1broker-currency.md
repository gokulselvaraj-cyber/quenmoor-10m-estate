# Apac1Broker Currency

The nightly batch picks up open apac1broker currency records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac1broker currency; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| currency no | str | 12 |
| broker ref | str | 12 |
| gross amount | dec | 15 |
| lien flag | bool | 1 |
| currency code | code | 3 |
| approved flag | bool | 1 |
| quantity | int | 9 |
| created by | str | 12 |
| remarks | str | 120 |
| updated ts | ts | 26 |

Owner: Reinsurance team.
