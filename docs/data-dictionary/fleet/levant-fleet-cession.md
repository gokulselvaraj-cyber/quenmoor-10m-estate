# Levant Fleet Cession

Every change to a levant fleet cession is written to the audit table with the user id and a timestamp.
Underwriting authority limits apply to the levant fleet cession; amounts above the limit go to a referral queue.

| Field | Type | Length |
|---|---|---|
| cession no | str | 12 |
| fleet ref | str | 12 |
| sum insured | dec | 15 |
| effective date | date | 8 |
| country code | code | 2 |
| contact email | str | 80 |
| expiry date | date | 8 |
| quantity | int | 9 |
| cargo class | code | 4 |
| cancelled flag | bool | 1 |

Owner: Operations team.
