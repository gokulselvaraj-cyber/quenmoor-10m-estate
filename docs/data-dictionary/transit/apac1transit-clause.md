# Apac1Transit Clause

Underwriting authority limits apply to the apac1transit clause; amounts above the limit go to a referral queue.
The nightly batch picks up open apac1transit clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| transit ref | str | 10 |
| peril code | code | 4 |
| lien flag | bool | 1 |
| approved flag | bool | 1 |
| vessel name | str | 40 |
| status code | code | 3 |
| rate pct | dec | 7 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |

Owner: Underwriting team.
