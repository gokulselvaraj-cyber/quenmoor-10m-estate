# Emea2Marine Depot

Underwriting authority limits apply to the emea2marine depot; amounts above the limit go to a referral queue.
The nightly batch picks up open emea2marine depot records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| depot no | str | 12 |
| marine ref | str | 10 |
| quantity | int | 9 |
| currency code | code | 3 |
| reserve amount | dec | 15 |
| priority | int | 3 |
| line count | int | 5 |
| contact email | str | 80 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |

Owner: Finance team.
