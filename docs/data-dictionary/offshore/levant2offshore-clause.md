# Levant2Offshore Clause

Underwriting authority limits apply to the levant2offshore clause; amounts above the limit go to a referral queue.
The nightly batch picks up open levant2offshore clause records and carries them into the bordereau extract.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| offshore ref | str | 16 |
| quantity | int | 9 |
| created by | str | 12 |
| gross weight kg | dec | 11 |
| contact email | str | 80 |
| vessel name | str | 40 |
| effective date | date | 8 |
| port of discharge | str | 5 |
| tax amount | dec | 13 |
| sum insured | dec | 15 |
| treaty ref | str | 12 |

Owner: Reinsurance team.
