# Amer1Inland Adjuster

Underwriting authority limits apply to the amer1inland adjuster; amounts above the limit go to a referral queue.
Every change to a amer1inland adjuster is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| inland ref | str | 12 |
| expiry date | date | 8 |
| insured name | str | 60 |
| line count | int | 5 |
| lien flag | bool | 1 |
| treaty ref | str | 12 |
| remarks | str | 120 |
| reserve amount | dec | 15 |
| tax amount | dec | 13 |
| voyage ref | str | 16 |
| surveyor ref | str | 12 |

Owner: Finance team.
