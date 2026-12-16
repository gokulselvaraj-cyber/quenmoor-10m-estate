# Amer Marine Invoice

Every change to a amer marine invoice is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the amer marine invoice; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| invoice no | str | 12 |
| marine ref | str | 12 |
| cargo class | code | 4 |
| port of loading | str | 5 |
| net amount | dec | 15 |
| sum insured | dec | 15 |
| updated ts | ts | 26 |
| remarks | str | 120 |
| country code | code | 2 |
| gross weight kg | dec | 11 |
| created ts | ts | 26 |
| peril code | code | 4 |
| line count | int | 5 |
| lien flag | bool | 1 |

Owner: Reinsurance team.
