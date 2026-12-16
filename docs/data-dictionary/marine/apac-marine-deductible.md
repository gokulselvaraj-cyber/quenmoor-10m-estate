# Apac Marine Deductible

The nightly batch picks up open apac marine deductible records and carries them into the bordereau extract.
Underwriting authority limits apply to the apac marine deductible; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| deductible no | str | 12 |
| marine ref | str | 16 |
| deductible amount | dec | 15 |
| remarks | str | 120 |
| created ts | ts | 26 |
| lien flag | bool | 1 |
| country code | code | 2 |
| cargo class | code | 4 |
| line count | int | 5 |

Owner: Claims team.
