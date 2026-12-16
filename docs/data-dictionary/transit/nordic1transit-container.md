# Nordic1Transit Container

Underwriting authority limits apply to the nordic1transit container; amounts above the limit go to a referral queue.
The nightly batch picks up open nordic1transit container records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| container no | str | 12 |
| transit ref | str | 10 |
| gross weight kg | dec | 11 |
| remarks | str | 120 |
| status code | code | 3 |
| priority | int | 3 |
| broker ref | str | 14 |
| quantity | int | 9 |
| rate pct | dec | 7 |
| lien flag | bool | 1 |
| line count | int | 5 |
| sum insured | dec | 15 |
| contact email | str | 80 |
| peril code | code | 4 |

Owner: Reinsurance team.
