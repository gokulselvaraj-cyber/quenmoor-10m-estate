# Amer1Offshore Clause

The nightly batch picks up open amer1offshore clause records and carries them into the bordereau extract.
Underwriting authority limits apply to the amer1offshore clause; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| clause no | str | 12 |
| offshore ref | str | 16 |
| reserve amount | dec | 15 |
| deductible amount | dec | 15 |
| insured name | str | 60 |
| port of loading | str | 5 |
| contact email | str | 80 |
| net amount | dec | 15 |
| quantity | int | 9 |
| cargo class | code | 4 |
| updated ts | ts | 26 |
| expiry date | date | 8 |

Owner: Reinsurance team.
