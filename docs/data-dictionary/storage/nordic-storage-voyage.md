# Nordic Storage Voyage

Every change to a nordic storage voyage is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the nordic storage voyage; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| voyage no | str | 12 |
| storage ref | str | 10 |
| vessel name | str | 40 |
| net amount | dec | 15 |
| cancelled flag | bool | 1 |
| insured name | str | 60 |
| currency code | code | 3 |
| country code | code | 2 |
| expiry date | date | 8 |
| contact email | str | 80 |
| port of loading | str | 5 |
| effective date | date | 8 |
| lien flag | bool | 1 |

Owner: Underwriting team.
