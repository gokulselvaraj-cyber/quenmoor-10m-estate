# Amer Marine Settlement

Underwriting authority limits apply to the amer marine settlement; amounts above the limit go to a referral queue.
Every change to a amer marine settlement is written to the audit table with the user id and a timestamp.

| Field | Type | Length |
|---|---|---|
| settlement no | str | 12 |
| marine ref | str | 12 |
| cancelled flag | bool | 1 |
| port of discharge | str | 5 |
| lien flag | bool | 1 |
| peril code | code | 4 |
| expiry date | date | 8 |
| broker ref | str | 14 |
| contact email | str | 80 |

Owner: Claims team.
