# Levant2Marine Adjuster

Every change to a levant2marine adjuster is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant2marine adjuster; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| adjuster no | str | 12 |
| marine ref | str | 10 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| surveyor ref | str | 12 |
| lien flag | bool | 1 |
| expiry date | date | 8 |
| insured name | str | 60 |
| created by | str | 12 |

Owner: Finance team.
