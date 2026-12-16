# Nordic1Project Lineslip

Underwriting authority limits apply to the nordic1project lineslip; amounts above the limit go to a referral queue.
Every change to a nordic1project lineslip is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| lineslip no | str | 12 |
| project ref | str | 16 |
| contact email | str | 80 |
| approved flag | bool | 1 |
| remarks | str | 120 |
| insured name | str | 60 |
| lien flag | bool | 1 |
| line count | int | 5 |
| cargo class | code | 4 |
| effective date | date | 8 |
| reserve amount | dec | 15 |
| expiry date | date | 8 |

Owner: Operations team.
