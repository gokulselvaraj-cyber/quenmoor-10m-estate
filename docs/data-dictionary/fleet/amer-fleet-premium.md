# Amer Fleet Premium

Underwriting authority limits apply to the amer fleet premium; amounts above the limit go to a referral queue.
The nightly batch picks up open amer fleet premium records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| premium no | str | 12 |
| fleet ref | str | 12 |
| sum insured | dec | 15 |
| created by | str | 12 |
| created ts | ts | 26 |
| tax amount | dec | 13 |
| contact email | str | 80 |
| line count | int | 5 |
| peril code | code | 4 |
| currency code | code | 3 |
| surveyor ref | str | 12 |
| remarks | str | 120 |
| quantity | int | 9 |
| broker ref | str | 14 |

Owner: Underwriting team.
